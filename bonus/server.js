const http = require('http');
const fs = require('fs');
const path = require('path');
const net = require('net');
const { WebSocketServer } = require('ws');
const { exec } = require('child_process');
const UI_PORT = Number(process.env.UI_PORT || 4242);
const DEFAULT_TEAMS_HOST = process.env.TEAMS_HOST || '127.0.0.1';
const DEFAULT_TEAMS_PORT = Number(process.env.TEAMS_PORT || 8080);
const PUBLIC_DIR = path.join(__dirname, 'public');
const MYTEAMS_SERVER_BIN = path.join(__dirname, '..', 'myteams_server');
const MYTEAMS_LIB_PATH = path.join(__dirname, '..', 'myteams');
const MYTEAMS_DB_FILE = path.join(__dirname, '..', 'myteams.db');
const PROJECT_ROOT = path.join(__dirname, '..');
let serverProcess = null;
function getContentType(filePath) {
  if (filePath.endsWith('.html')) return 'text/html; charset=utf-8';
  if (filePath.endsWith('.css')) return 'text/css; charset=utf-8';
  if (filePath.endsWith('.js')) return 'application/javascript; charset=utf-8';
  if (filePath.endsWith('.json')) return 'application/json; charset=utf-8';
  return 'text/plain; charset=utf-8';
}
function extractQuotedArgs(input) {
  const args = [];
  const re = /"([^"]*)"/g;
  let match = null;
  while ((match = re.exec(input)) !== null) {
    args.push(match[1]);
  }
  return args;
}
function parseProtocolLine(line) {
  const codeMatch = line.match(/^(\d{3})(?:\s+(.*))?$/);
  if (!codeMatch) {
    return {
      code: null,
      args: [],
      raw: line,
    };
  }
  const code = Number(codeMatch[1]);
  const rest = codeMatch[2] || '';
  return {
    code,
    args: extractQuotedArgs(rest),
    raw: line,
  };
}
function startTeamsServer(callback) {
  if (!fs.existsSync(MYTEAMS_SERVER_BIN)) {
    if (callback) callback(false, `Binary not found: ${MYTEAMS_SERVER_BIN}`);
    return;
  }
  const terminalOptions = [
    { cmd: 'xterm', args: ['-hold', '-e'] },
    { cmd: 'xfce4-terminal', args: ['--hold', '-x'] },
    { cmd: 'konsole', args: ['--hold', '-e'] },
  ];
  const serverCmd = `cd "${PROJECT_ROOT}" && LD_LIBRARY_PATH=./myteams ./myteams_server ${DEFAULT_TEAMS_PORT}`;
  let opened = false;
  for (const term of terminalOptions) {
    try {
      const { execSync } = require('child_process');
      const fullCmd = `${term.cmd} ${term.args.join(' ')} bash -c "${serverCmd}"`;
      execSync(`which ${term.cmd}`, { stdio: 'ignore' });
      exec(fullCmd, (err) => {
        if (!err) {
          console.log(`[Server] Terminal opened with ${term.cmd}`);
        }
      });
      opened = true;
      if (callback) callback(true, `Server started in ${term.cmd}`);
      return;
    } catch (e) {
    }
  }
  if (!opened) {
    console.log('[Server] No terminal emulator found, running in background...');
    const { spawn } = require('child_process');
    const proc = spawn('bash', ['-c', serverCmd], {
      stdio: 'inherit',
      detached: false,
    });
    serverProcess = proc;
    console.log('[Server] myTeams server started in background');
    if (callback) callback(true, 'Server started in background');
  }
}
function stopTeamsServer(callback) {
  if (serverProcess) {
    serverProcess.kill('SIGINT');
    serverProcess = null;
    setTimeout(() => {
      console.log('[Server] Stopped myTeams server process');
      if (callback) callback(true, 'Server stopped');
    }, 500);
  } else {
    exec('pkill -SIGINT -f "myteams_server" || true', (err) => {
      console.log('[Server] Stopped myTeams server process');
      if (callback) callback(true, 'Server stopped');
    });
  }
}
const server = http.createServer((req, res) => {
  const urlPath = req.url === '/' ? '/index.html' : req.url;
  const safePath = path.normalize(urlPath).replace(/^\/+/, '');
  const filePath = path.join(PUBLIC_DIR, safePath);
  if (!filePath.startsWith(PUBLIC_DIR)) {
    res.writeHead(403, { 'Content-Type': 'text/plain; charset=utf-8' });
    res.end('Forbidden');
    return;
  }
  fs.readFile(filePath, (err, data) => {
    if (err) {
      res.writeHead(404, { 'Content-Type': 'text/plain; charset=utf-8' });
      res.end('Not found');
      return;
    }
    res.writeHead(200, { 'Content-Type': getContentType(filePath) });
    res.end(data);
  });
});
const wss = new WebSocketServer({ server });
wss.on('connection', (ws) => {
  let tcp = null;
  let tcpBuffer = '';
  function send(payload) {
    if (ws.readyState === ws.OPEN) {
      ws.send(JSON.stringify(payload));
    }
  }
  function closeTcp() {
    if (tcp) {
      tcp.destroy();
      tcp = null;
      tcpBuffer = '';
    }
  }
  send({
    type: 'ready',
    defaults: {
      host: DEFAULT_TEAMS_HOST,
      port: DEFAULT_TEAMS_PORT,
    },
  });
  ws.on('message', (raw) => {
    let message;
    try {
      message = JSON.parse(raw.toString());
    } catch (e) {
      send({ type: 'ui_error', text: 'Invalid JSON message from browser.' });
      return;
    }
    if (message.type === 'start_server') {
      startTeamsServer((success, msg) => {
        send({ 
          type: 'server_ctrl',
          action: 'start',
          success,
          message: msg
        });
      });
      return;
    }
    if (message.type === 'stop_server') {
      stopTeamsServer((success, msg) => {
        send({ 
          type: 'server_ctrl',
          action: 'stop',
          success,
          message: msg
        });
        if (success) {
          closeTcp();
          send({ type: 'status', connected: false });
        }
      });
      return;
    }
    if (message.type === 'connect') {
      const host = (message.host || DEFAULT_TEAMS_HOST).trim();
      const port = Number(message.port || DEFAULT_TEAMS_PORT);
      if (!host || !Number.isFinite(port) || port <= 0 || port > 65535) {
        send({ type: 'ui_error', text: 'Invalid host or port.' });
        return;
      }
      closeTcp();
      tcp = net.createConnection({ host, port }, () => {
        send({ type: 'status', connected: true, host, port });
      });
      tcp.on('data', (chunk) => {
        tcpBuffer += chunk.toString('utf8');
        let newlineIndex = tcpBuffer.indexOf('\n');
        while (newlineIndex !== -1) {
          const line = tcpBuffer.slice(0, newlineIndex).replace(/\r$/, '');
          tcpBuffer = tcpBuffer.slice(newlineIndex + 1);
          if (line.length > 0) {
            send({
              type: 'server_line',
              line,
              parsed: parseProtocolLine(line),
            });
          }
          newlineIndex = tcpBuffer.indexOf('\n');
        }
      });
      tcp.on('error', (err) => {
        send({ type: 'status', connected: false });
        send({ type: 'tcp_error', text: err.message });
        closeTcp();
      });
      tcp.on('close', () => {
        send({ type: 'status', connected: false });
        closeTcp();
      });
      return;
    }
    if (message.type === 'disconnect') {
      closeTcp();
      send({ type: 'status', connected: false });
      return;
    }
    if (message.type === 'command') {
      if (!tcp) {
        send({ type: 'ui_error', text: 'Not connected to myTeams server.' });
        return;
      }
      const cmd = String(message.text || '').trim();
      if (!cmd.startsWith('/')) {
        send({ type: 'ui_error', text: 'Commands must start with /' });
        return;
      }
      tcp.write(`${cmd}\n`);
      send({ type: 'client_line', line: cmd });
      return;
    }
    send({ type: 'ui_error', text: `Unknown message type: ${message.type}` });
  });
  ws.on('close', () => {
    closeTcp();
  });
});
server.listen(UI_PORT, () => {
  console.log(`myTeams bonus UI listening on http://localhost:${UI_PORT}`);
  console.log(`Default myTeams target: ${DEFAULT_TEAMS_HOST}:${DEFAULT_TEAMS_PORT}`);
  console.log('[Server] Auto-starting myTeams server...');
  startTeamsServer((success, msg) => {
    if (success) {
      console.log(`[Server] myTeams server started: ${msg}`);
    } else {
      console.error(`[Server] Failed to start myTeams server: ${msg}`);
    }
  });
});

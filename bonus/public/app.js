const stopServerBtn = document.getElementById('stopServerBtn');
const commandForm = document.getElementById('commandForm');
const commandInput = document.getElementById('commandInput');
const consoleLog = document.getElementById('consoleLog');
const usersList = document.getElementById('usersList');
const teamsList = document.getElementById('teamsList');
const statusLed = document.getElementById('statusLed');
const statusText = document.getElementById('statusText');
const currentUser = document.getElementById('currentUser');
const users = new Map();
const teams = new Map();
let ws = null;
let connected = false;
let me = null;
let silentMode = false;
function addLogLine(text, type = 'server') {
  const div = document.createElement('div');
  div.className = `log-line ${type}`;
  div.textContent = text;
  consoleLog.appendChild(div);
  consoleLog.scrollTop = consoleLog.scrollHeight;
}
function looksLikeUuid(value) {
  return /^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{12}$/.test(value || '');
}
function renderUsers() {
  usersList.innerHTML = '';
  if (users.size === 0) {
    usersList.innerHTML = '<div class="entry"><small>No users cached yet.</small></div>';
    return;
  }
  [...users.values()]
    .sort((a, b) => a.name.localeCompare(b.name))
    .forEach((u) => {
      const node = document.createElement('div');
      node.className = 'entry';
      node.innerHTML = `<div>${u.name}</div><small>${u.uuid}</small><br><small>Status: ${u.status ? 'ONLINE' : 'OFFLINE'}</small>`;
      usersList.appendChild(node);
    });
}
function renderTeams() {
  teamsList.innerHTML = '';
  if (teams.size === 0) {
    teamsList.innerHTML = '<div class="entry"><small>No teams cached yet.</small></div>';
    return;
  }
  [...teams.values()]
    .sort((a, b) => a.name.localeCompare(b.name))
    .forEach((t) => {
      const node = document.createElement('div');
      node.className = 'entry';
      node.innerHTML = `<div>${t.name}</div><small>${t.uuid}</small><br><small>${t.description}</small>`;
      teamsList.appendChild(node);
    });
}
function setConnectedState(nextState, info = '') {
  connected = nextState;
  statusLed.className = connected ? 'led led-on' : 'led led-off';
  statusText.textContent = connected ? `Connected ${info}` : 'Disconnected';
}
function applyProtocol(parsed) {
  if (!parsed || parsed.code === null) {
    return;
  }
  const args = parsed.args || [];
  if (parsed.code === 7 && args.length >= 2) {
    const [uuid, name] = args;
    users.set(uuid, { uuid, name, status: 1 });
    me = { uuid, name };
    currentUser.textContent = `Current user: ${name} (${uuid})`;
    renderUsers();
    return;
  }
  if (parsed.code === 221 && args.length >= 2) {
    const [uuid, name] = args;
    users.set(uuid, { uuid, name, status: 0 });
    if (me && me.uuid === uuid) {
      me = null;
      currentUser.textContent = 'No active session';
    }
    renderUsers();
    return;
  }
  if (parsed.code === 777 && args.length >= 3) {
    const [uuid, name, description] = args;
    teams.set(uuid, { uuid, name, description });
    renderTeams();
    return;
  }
  if (parsed.code === 1 && args.length >= 3) {
    if (looksLikeUuid(args[0]) && (args[2] === '0' || args[2] === '1')) {
      users.set(args[0], {
        uuid: args[0],
        name: args[1],
        status: Number(args[2]),
      });
      renderUsers();
      return;
    }
    if (looksLikeUuid(args[0])) {
      teams.set(args[0], {
        uuid: args[0],
        name: args[1],
        description: args[2],
      });
      renderTeams();
    }
  }
}
function send(msg) {
  if (!ws || ws.readyState !== WebSocket.OPEN) {
    addLogLine('[UI] WebSocket is not ready.', 'error');
    return;
  }
  ws.send(JSON.stringify(msg));
}
function sendSilent(cmd) {
  if (!ws || ws.readyState !== WebSocket.OPEN) {
    return;
  }
  ws.send(JSON.stringify({ type: 'command', text: cmd }));
}
function initSocket() {
  ws = new WebSocket(`ws://${window.location.host}`);

  ws.addEventListener('open', () => {
    addLogLine('[UI] Bridge connected.', 'client');
  });
  ws.addEventListener('message', (event) => {
    let msg = null;
    try {
      msg = JSON.parse(event.data);
    } catch (e) {
      addLogLine(`[UI] Invalid bridge payload: ${event.data}`, 'error');
      return;
    }
    if (msg.type === 'ready') {
      addLogLine('[UI] Bridge ready.', 'client');
      setTimeout(() => {
        send({ type: 'connect', host: msg.defaults.host, port: msg.defaults.port });
      }, 8000);
      return;
    }
    if (msg.type === 'server_ctrl') {
      const action = msg.action === 'start' ? 'Started' : 'Stopped';
      const status = msg.success ? 'success' : 'error';
      addLogLine(`[Server] ${action}: ${msg.message}`, status);
      if (msg.success && msg.action === 'stop') {
        stopServerBtn.disabled = false;
      } else if (!msg.success && msg.action === 'stop') {
        stopServerBtn.disabled = false;
      }
      return;
    }
    if (msg.type === 'status') {
      if (msg.connected) {
        setConnectedState(true, `to ${msg.host}:${msg.port}`);
        silentMode = true;
        setTimeout(() => {
          sendSilent('/login "leo"');
          setTimeout(() => {
            sendSilent('/users');
            setTimeout(() => {
              sendSilent('/list');
              setTimeout(() => {
                sendSilent('/logout');
                setTimeout(() => {
                  silentMode = false;
                }, 500);
              }, 500);
            }, 500);
          }, 500);
        }, 500);
      } else {
        setConnectedState(false);
      }
      return;
    }
    if (msg.type === 'client_line') {
      if (!silentMode) addLogLine(`> ${msg.line}`, 'client');
      return;
    }
    if (msg.type === 'server_line') {
      if (!silentMode) addLogLine(`< ${msg.line}`, 'server');
      applyProtocol(msg.parsed);
      return;
    }
    if (msg.type === 'ui_error' || msg.type === 'tcp_error') {
      addLogLine(`[ERR] ${msg.text}`, 'error');
    }
  });
  ws.addEventListener('close', () => {
    setConnectedState(false);
    addLogLine('[UI] Bridge closed.', 'error');
  });
}
stopServerBtn.addEventListener('click', () => {
  stopServerBtn.disabled = true;
  send({ type: 'stop_server' });
});
commandForm.addEventListener('submit', (event) => {
  event.preventDefault();
  const cmd = commandInput.value.trim();
  if (!cmd) {
    return;
  }
  send({ type: 'command', text: cmd });
  commandInput.value = '';
});
window.addEventListener('load', () => {
  stopServerBtn.disabled = false;
  addLogLine('[UI] Interface initialized. Server is auto-starting...', 'client');
});
initSocket();
renderUsers();
renderTeams();
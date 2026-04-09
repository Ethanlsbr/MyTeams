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
const teamChannels = new Map(); // Store channels per team
const channelThreads = new Map(); // Store threads per channel
const threadComments = new Map(); // Store comments per thread
let ws = null;
let connected = false;
let me = null;
let silentMode = false;
let currentTeamContext = null; // Track which team we're viewing channels for
let currentChannelContext = null; // Track which channel we're viewing threads for
let lastThreadContext = null; // Track the last thread ID for associating comments
let isLoadingChannels = false; // Flag to know if 001s are channels or teams
let isLoadingThreads = false; // Flag to know if 001s are threads
let isLoadingComments = false; // Flag to know if 001s are comments
let teamsToLoadChannels = []; // Queue of team IDs to load channels for
let currentLoadingTeamIndex = 0; // Index in the queue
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
      // Team entry
      const teamNode = document.createElement('div');
      teamNode.className = 'entry team-entry';
      teamNode.innerHTML = `<div><strong>${t.name}</strong></div><small>${t.uuid}</small><br><small>${t.description}</small>`;
      teamsList.appendChild(teamNode);
      
      // Channels under this team
      const channels = teamChannels.get(t.uuid) || [];
      if (channels.length > 0) {
        channels.forEach((ch) => {
          const channelNode = document.createElement('div');
          channelNode.className = 'entry channel-entry';
          channelNode.style.marginLeft = '20px';
          channelNode.style.opacity = '0.8';
          channelNode.innerHTML = `<div># ${ch.name}</div><small>${ch.uuid}</small><br><small>${ch.description}</small>`;
          teamsList.appendChild(channelNode);
          
          // Threads under this channel
          const threads = channelThreads.get(ch.uuid) || [];
          if (threads.length > 0) {
            threads.forEach((thread) => {
              const threadNode = document.createElement('div');
              threadNode.className = 'entry thread-entry';
              threadNode.style.marginLeft = '40px';
              threadNode.style.opacity = '0.7';
              threadNode.innerHTML = `<div>📌 ${thread.title}</div><small>${thread.uuid}</small><br><small>${thread.body}</small>`;
              teamsList.appendChild(threadNode);
              
              // Comments under this thread
              const comments = threadComments.get(thread.uuid) || [];
              if (comments.length > 0) {
                comments.forEach((comment) => {
                  const commentNode = document.createElement('div');
                  commentNode.className = 'entry comment-entry';
                  commentNode.style.marginLeft = '60px';
                  commentNode.style.opacity = '0.6';
                  commentNode.innerHTML = `<div>💬 ${comment.content}</div><small>${comment.uuid}</small>`;
                  teamsList.appendChild(commentNode);
                });
              }
            });
          }
        });
      }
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
  if (parsed.code === 777) {
    if (isLoadingComments && lastThreadContext && args.length >= 2) {
      // This is a comment created: args[0] = comment_id, args[1] = content
      if (!threadComments.has(lastThreadContext)) {
        threadComments.set(lastThreadContext, []);
      }
      threadComments.get(lastThreadContext).push({
        uuid: args[0],
        content: args[1],
      });
      renderTeams();
    } else if (isLoadingThreads && currentChannelContext && args.length >= 3) {
      // This is a thread created: args[0] = thread_id, args[1] = title, args[2] = body
      lastThreadContext = args[0]; // Store thread ID for later comment association
      if (!channelThreads.has(currentChannelContext)) {
        channelThreads.set(currentChannelContext, []);
      }
      channelThreads.get(currentChannelContext).push({
        uuid: args[0],
        title: args[1],
        body: args[2],
      });
      renderTeams();
    } else if (isLoadingChannels && currentTeamContext && args.length >= 3) {
      // This is a channel created
      if (!teamChannels.has(currentTeamContext)) {
        teamChannels.set(currentTeamContext, []);
      }
      teamChannels.get(currentTeamContext).push({
        uuid: args[0],
        name: args[1],
        description: args[2],
      });
      renderTeams();
    } else if (args.length >= 3) {
      // This is a team created
      teams.set(args[0], { uuid: args[0], name: args[1], description: args[2] });
      // If in silent mode, queue this team for channel loading
      if (silentMode && !teamsToLoadChannels.includes(args[0])) {
        teamsToLoadChannels.push(args[0]);
      }
      renderTeams();
    }
    return;
  }

  if (parsed.code === 394 && args.length >= 1) {
    // Context switched - extract team ID from server response
    currentTeamContext = args[0]; // Use the ID from server, not from client command
    currentChannelContext = null; // Reset channel context when switching teams
    lastThreadContext = null;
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
      // Distinguish between comments, threads, channels and teams based on context
      if (isLoadingComments && lastThreadContext) {
        // This is a comment: args[0] = id, args[1] = author, args[2] = timestamp, args[3] = content
        if (!threadComments.has(lastThreadContext)) {
          threadComments.set(lastThreadContext, []);
        }
        threadComments.get(lastThreadContext).push({
          uuid: args[0],
          content: args[3] || args[1], // args[3] if 4+ args, else fallback
        });
        renderTeams();
      } else if (isLoadingThreads && currentChannelContext) {
        // This is a thread: args[0] = id, args[1] = author, args[2] = timestamp, args[3] = title, args[4] = body
        lastThreadContext = args[0]; // Store thread ID for later comment association
        if (!channelThreads.has(currentChannelContext)) {
          channelThreads.set(currentChannelContext, []);
        }
        channelThreads.get(currentChannelContext).push({
          uuid: args[0],
          title: args[3] || 'Untitled',
          body: args[4] || '',
        });
        renderTeams();
      } else if (isLoadingChannels && currentTeamContext) {
        // This is a channel
        if (!teamChannels.has(currentTeamContext)) {
          teamChannels.set(currentTeamContext, []);
        }
        teamChannels.get(currentTeamContext).push({
          uuid: args[0],
          name: args[1],
          description: args[2],
        });
        // Set currentChannelContext to the first channel (for threads/comments)
        if (!currentChannelContext) {
          currentChannelContext = args[0];
        }
        renderTeams();
      } else {
        // This is a team - add to queue if in silent mode
        const teamData = {
          uuid: args[0],
          name: args[1],
          description: args[2],
        };
        teams.set(args[0], teamData);
        if (silentMode) {
          teamsToLoadChannels.push(args[0]); // Queue for channel loading
        }
        renderTeams();
      }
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

function loadTeamsChannels() {
  if (currentLoadingTeamIndex >= teamsToLoadChannels.length) {
    // Done loading all channels
    sendSilent('/logout');
    setTimeout(() => {
      silentMode = false;
    }, 500);
    return;
  }
  
  const teamId = teamsToLoadChannels[currentLoadingTeamIndex];
  currentLoadingTeamIndex++;
  sendSilent(`/use "${teamId}"`);
  setTimeout(() => {
    sendSilent('/channels');
    setTimeout(() => {
      loadTeamsChannels(); // Load next team's channels
    }, 300);
  }, 300);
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
              // Wait for /list to finish, then load channels for each team
              setTimeout(() => {
                if (teamsToLoadChannels.length > 0) {
                  loadTeamsChannels();
                } else {
                  sendSilent('/logout');
                  setTimeout(() => {
                    silentMode = false;
                  }, 500);
                }
              }, 1000);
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
      // Track which command was sent for context
      if (msg.line.startsWith('/comments')) {
        isLoadingComments = true;
        isLoadingThreads = false;
        isLoadingChannels = false;
        // Clear old comments when reloading
        if (lastThreadContext) {
          threadComments.delete(lastThreadContext);
        }
      } else if (msg.line.startsWith('/threads')) {
        isLoadingThreads = true;
        isLoadingComments = false;
        isLoadingChannels = false;
        lastThreadContext = null; // Reset for new thread listing
        // Clear old threads when reloading
        if (currentChannelContext) {
          channelThreads.delete(currentChannelContext);
        }
      } else if (msg.line.startsWith('/channels')) {
        isLoadingChannels = true;
        isLoadingThreads = false;
        isLoadingComments = false;
        currentChannelContext = null; // Reset for new channel listing        // Clear old channels when reloading
        if (currentTeamContext) {
          teamChannels.delete(currentTeamContext);
        }      } else if (msg.line.startsWith('/use')) {
        currentChannelContext = null; // Reset channel context when switching team
        lastThreadContext = null; // Reset thread context
      } else if (msg.line.startsWith('/list')) {
        isLoadingChannels = false;
        isLoadingThreads = false;
        isLoadingComments = false;
        teamsToLoadChannels = []; // Reset team list
        currentLoadingTeamIndex = 0;
        currentChannelContext = null;
        lastThreadContext = null;
      } else if (msg.line.startsWith('/users')) {
        isLoadingChannels = false;
        isLoadingThreads = false;
        isLoadingComments = false;
      }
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
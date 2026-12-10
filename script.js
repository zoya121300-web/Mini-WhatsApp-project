let user = localStorage.getItem('wa_user') || '';
let chats = JSON.parse(localStorage.getItem('wa_chats2') || '[{"name":"Zoya Naeem","last":"Hello!","emoji":"👩"},{"name":"Class Group","last":"When is the assignment?","emoji":"👥"},{"name":"Mom","last":"Did you eat food?","emoji":"❤️"}]');
let allMsgs = JSON.parse(localStorage.getItem('wa_msgs2') || '{"Zoya Naeem":[{"t":"Hello!","me":false}],"Class Group":[{"t":"When is the assignment?","me":false}],"Mom":[{"t":"Did you eat food?","me":false}]}');
let active = 0, tab = 'chats';

function save() {
  localStorage.setItem('wa_chats2', JSON.stringify(chats));
  localStorage.setItem('wa_msgs2', JSON.stringify(allMsgs));
}

function render() {
  let app = document.getElementById('app');
  if (!user) {
    app.innerHTML = `<div class="login"><div class="login-card"><h1>WhatsApp</h1><p>ConnectU - Real WhatsApp Style</p><input id="n" placeholder="Enter Your Name"><input id="p" placeholder="Phone Number"><button onclick="doLogin()">Login / Continue</button><p style="font-size:12px;margin-top:15px">By Zoya Naeem - Semester Project</p></div></div>`;
    return;
  }

  let list = '';
  if (tab === 'chats') {
    list = chats.map((c, i) => `<div class="c-item ${i === active ? 'active' : ''}" onclick="openChat(${i})"><div class="avatar">${c.emoji}</div><div style="flex:1"><b>${c.name}</b><br><small>${c.last}</small></div><small>Now</small></div>`).join('');
  } else if (tab === 'status') {
    list = `<div class="c-item"><div class="avatar">👤</div><div><b>My Status</b><br><small>Tap to add status</small></div></div>` + chats.map(c => `<div class="c-item"><div class="avatar">${c.emoji}</div><div><b>${c.name}</b><br><small>Today, 2:00 PM</small></div></div>`).join('');
  } else if (tab === 'calls') {
    list = chats.map(c => `<div class="c-item"><div class="avatar">${c.emoji}</div><div style="flex:1"><b>${c.name}</b><br><small>Missed Voice Call</small></div><span>📞</span></div>`).join('');
  } else {
    list = `<div class="setting-row"><span>Profile - ${user}</span><button>Edit</button></div>
    <div class="setting-row"><span>Notifications</span><button>ON</button></div>
    <div class="setting-row"><span>Dark Mode</span><button>ON</button></div>
    <div class="setting-row"><span>Privacy</span><button>></button></div>
    <div class="setting-row"><span>Storage</span><button>></button></div>
    <div class="setting-row"><span>Help</span><button>></button></div>
    <div style="padding:15px"><button onclick="logout()" style="width:100%;padding:12px;background:#ea0038;color:white;border:none;border-radius:8px">Logout</button></div>`;
  }

  let chat = chats[active];
  let msgsHtml = (allMsgs[chat.name] || []).map(m => `<div class="msg ${m.me ? 'me' : ''}">${m.t}<small>${m.me ? 'You - Now' : 'Now'}</small></div>`).join('');

  app.innerHTML = `<div class="wa" id="waBox">
  <div class="sidebar"><div class="side-head"><b>WhatsApp</b><span>💬 - Menu</span></div>
  <div class="tabs"><button class="${tab === 'chats' ? 'active' : ''}" onclick="setTab('chats')">Chats</button><button class="${tab === 'status' ? 'active' : ''}" onclick="setTab('status')">Status</button><button class="${tab === 'calls' ? 'active' : ''}" onclick="setTab('calls')">Calls</button><button class="${tab === 'settings' ? 'active' : ''}" onclick="setTab('settings')">Settings</button></div>
  <div class="search"><input placeholder="Search or start new chat" onkeydown="if(event.key==='Enter')addChat(this.value)"></div>
  <div class="chat-list">${list}</div></div>
  <div class="chat-area"><div class="chat-head"><span class="back" onclick="back()">Back</span><div class="avatar" style="width:38px;height:38px;font-size:18px">${chat.emoji}</div><div style="flex:1"><b>${chat.name}</b><br><small style="color:#00a884">online</small></div><span>Video - Call - Menu</span></div>
  <div class="msgs">${msgsHtml || '<p style="color:#8696a0;text-align:center">No messages yet</p>'}</div>
  <div class="input-bar"><span style="font-size:22px">Emoji - Attach</span><input id="mi" placeholder="Type a message" onkeydown="if(event.key==='Enter')send()"><button onclick="send()">Send</button></div>
  </div></div>`;
}

function doLogin() {
  let n = document.getElementById('n').value.trim();
  if (!n) return alert('Please enter your name');
  user = n;
  localStorage.setItem('wa_user', n);
  render();
}

function logout() { localStorage.removeItem('wa_user'); user = ''; render(); }
function setTab(t) { tab = t; render(); }
function openChat(i) { active = i; document.getElementById('waBox')?.classList.add('show-chat'); render(); }
function back() { document.getElementById('waBox')?.classList.remove('show-chat'); render(); }
function addChat(v) { if (!v.trim()) return; chats.unshift({ name: v, last: 'New chat started', emoji: '👤' }); allMsgs[v] = []; save(); render(); }
function send() {
  let inp = document.getElementById('mi');
  let t = inp.value.trim();
  if (!t) return;
  let name = chats[active].name;
  if (!allMsgs[name]) allMsgs[name] = [];
  allMsgs[name].push({ t: t, me: true });
  chats[active].last = t;
  save(); render();
  setTimeout(() => { allMsgs[name].push({ t: 'Yes, I understand!', me: false }); save(); render(); }, 800);
}
render();

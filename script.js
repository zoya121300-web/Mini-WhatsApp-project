// Mini WhatsApp - ConnectU - Simple Working Version
const app = document.getElementById('app');
let currentUser = localStorage.getItem('wa_user') || '';
let chats = JSON.parse(localStorage.getItem('wa_chats') || '{}');
let messages = JSON.parse(localStorage.getItem('wa_msgs') || '{}');

function save(){ localStorage.setItem('wa_chats', JSON.stringify(chats)); localStorage.setItem('wa_msgs', JSON.stringify(messages)); }

function showLogin(){
  app.innerHTML = `<div class="login-box">
    <h1>💬 ConnectU</h1><p>Mini WhatsApp</p>
    <input id="name" placeholder="Apna naam likho" />
    <button onclick="login()">Login / Start Chatting</button>
  </div>`;
}
function login(){
  let n = document.getElementById('name').value.trim();
  if(!n) return alert('Naam likho!');
  currentUser = n; localStorage.setItem('wa_user', n);
  if(!chats['General']) chats['General'] = true;
  save(); showChats();
}
function showChats(){
  let list = Object.keys(chats).map(c=>`<div class="chat-item" onclick="openChat('${c}')">💬 <b>${c}</b><span>Tap to chat →</span></div>`).join('');
  app.innerHTML = `<div class="header"><b>💬 ConnectU</b><span>Hi, ${currentUser}</span></div>
  <div class="chats">${list || '<p>No chats yet</p>'}</div>
  <div class="new-chat"><input id="newChatName" placeholder="New chat / Group name" /><button onclick="newChat()">+ New Chat</button></div>
  <button class="logout" onclick="logout()">Logout</button>`;
}
function newChat(){
  let n = document.getElementById('newChatName').value.trim();
  if(!n) return; chats[n]=true; save(); showChats();
}
function openChat(name){
  let msgs = messages[name]||[];
  let html = msgs.map(m=>`<div class="msg ${m.me?'me':'other'}"><b>${m.me?currentUser:name}:</b> ${m.text}</div>`).join('');
  app.innerHTML = `<div class="header"><button onclick="showChats()">← Back</button><b>${name}</b></div>
  <div class="messages">${html || '<p style="text-align:center;color:#888">No messages yet. Say Hi! 👋</p>'}</div>
  <div class="input-bar"><input id="msgInput" placeholder="Type a message..." onkeydown="if(event.key==='Enter')sendMsg('${name}')"/><button onclick="sendMsg('${name}')">Send ➤</button></div>`;
}
function sendMsg(name){
  let inp = document.getElementById('msgInput');
  let t = inp.value.trim(); if(!t) return;
  if(!messages[name]) messages[name]=[];
  messages[name].push({text:t, me:true}); save(); openChat(name);
}
function logout(){ localStorage.removeItem('wa_user'); currentUser=''; showLogin(); }

if(currentUser) showChats(); else showLogin();

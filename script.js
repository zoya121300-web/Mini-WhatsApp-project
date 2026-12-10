let user = localStorage.getItem('wa_user') || '';
let myStatus = localStorage.getItem('wa_status') || 'Hey there! I am using ConnectU.';
let chats = JSON.parse(localStorage.getItem('wa_chats3') || '[{"name":"Meta AI","last":"Ask me anything! I am Meta AI.","emoji":"🤖","type":"ai"},{"name":"Zoya Naeem","last":"Hello!","emoji":"👩","type":"person"},{"name":"Class Group","last":"When is the assignment?","emoji":"👥","type":"group"},{"name":"Mom","last":"Did you eat food?","emoji":"❤️","type":"person"}]');
let allMsgs = JSON.parse(localStorage.getItem('wa_msgs3') || '{"Meta AI":[{"t":"Hi! I am Meta AI. Ask me anything - Who developed this app? What is WhatsApp? Tell me a joke.","me":false}],"Zoya Naeem":[{"t":"Hello!","me":false}],"Class Group":[{"t":"When is the assignment?","me":false}],"Mom":[{"t":"Did you eat food?","me":false}]}');
let statuses = JSON.parse(localStorage.getItem('wa_status_list') || '[{"name":"Zoya Naeem","text":"At University 📚","emoji":"👩"},{"name":"Class Group","text":"Project Day! 💻","emoji":"👥"}]');
let active = 0, tab = 'chats', showEmoji = false, searchText = '';

function save(){ localStorage.setItem('wa_chats3', JSON.stringify(chats)); localStorage.setItem('wa_msgs3', JSON.stringify(allMsgs)); localStorage.setItem('wa_status_list', JSON.stringify(statuses)); localStorage.setItem('wa_status', myStatus); }

function smartReply(text, name, type){
  let t = text.toLowerCase();
  if(type === 'ai'){
    if(t.includes('who developed') || t.includes('who made') || t.includes('developer') || t.includes('kisne')) return "This app was developed by Zoya Naeem for her Semester Project. It is called ConnectU - Mini WhatsApp, built with HTML, CSS and JavaScript and hosted on Vercel.";
    if(t.includes('hello') || t.includes('hi') || t.includes('hey')) return "Hello! How are you? I am Meta AI. You can ask me about this project, WhatsApp features, or anything else.";
    if(t.includes('joke')) return "Why did the developer go broke? Because he used up all his cache! 😂 Want another one?";
    if(t.includes('whatsapp')) return "WhatsApp is a messaging app. This project is a clone of it with Chats, Status, Calls, Settings and Meta AI.";
    if(t.includes('assignment')) return "Your assignment is about the Mini WhatsApp project. Make sure to show the Live Vercel link to your teacher!";
    if(t.includes('love') || t.includes('like you')) return "Thank you! I am just an AI assistant inside this app, but I appreciate it!";
    if(t.includes('bye')) return "Bye! Take care. Come back soon to chat again.";
    if(t.includes('how are you')) return "I am doing great! Thanks for asking. How about you?";
    return "Great question! As Meta AI, I think: '" + text + "' is interesting. Can you tell me more about it? I can help with study, coding, and project ideas.";
  }
  if(name === 'Mom'){
    if(t.includes('food') || t.includes('khana')) return "Good, I ate food. Did you eat?";
    if(t.includes('hello') || t.includes('hi')) return "Hello Beta! How are you? Did you reach home?";
    if(t.includes('love')) return "Love you too Beta ❤️";
    return "Okay Beta, take care of yourself. Call me when you are free.";
  }
  if(type === 'group'){
    if(t.includes('assignment')) return "Assignment is due tomorrow! Everyone submit on time.";
    if(t.includes('hello') || t.includes('hi')) return "Hi everyone! 👋";
    if(t.includes('project')) return "Our project is almost done. We just need to present it.";
    return "Yes, I agree with you. What does everyone else think?";
  }
  if(t.includes('who developed')) return "This app was developed by Zoya Naeem.";
  if(t.includes('hello') || t.includes('hi')) return "Hello! How are you doing today?";
  if(t.includes('how are you')) return "I am fine, thanks! And you?";
  if(t.includes('assignment')) return "Assignment is almost done, don't worry.";
  if(t.includes('bye')) return "Bye, talk to you later!";
  return "Okay, I understand. Tell me more!";
}

function render(){
  let app = document.getElementById('app');
  if(!user){
    app.innerHTML = `<div class="login"><div class="login-card"><h1>WhatsApp</h1><p>ConnectU - Real WhatsApp Style</p><input id="n" placeholder="Enter Your Name"><input id="p" placeholder="Phone Number"><button onclick="doLogin()">Login / Continue</button><p style="font-size:12px;margin-top:15px">By Zoya Naeem - Semester Project</p></div></div>`;
    return;
  }
  let filtered = chats.filter(c => c.name.toLowerCase().includes(searchText.toLowerCase()));
  let listHtml = '';
  if(tab === 'chats'){
    listHtml = filtered.map(c => { let idx = chats.indexOf(c); return `<div class="c-item ${idx===active?'active':''}" onclick="openChat(${idx})"><div class="avatar">${c.emoji}</div><div style="flex:1;min-width:0"><b>${c.name} ${c.type==='ai'?'✨':''}</b><br><small>${c.last}</small></div><small>Now</small></div>` }).join('') || '<p style="padding:20px;color:#8696a0">No chats found. Type in search to create new chat.</p>';
  } else if(tab === 'status'){
    listHtml = `<div class="status-box"><h3>My Status</h3><p style="color:#8696a0;margin:8px 0">${myStatus}</p><input id="newStatus" placeholder="Write new status..."><button class="call-btn" onclick="addStatus()">+ Add Status</button></div>` + statuses.map(s => `<div class="c-item"><div class="avatar">${s.emoji}</div><div><b>${s.name}</b><br><small>${s.text}</small></div><small>Today</small></div>`).join('');
  } else if(tab === 'calls'){
    listHtml = chats.map(c => `<div class="c-item"><div class="avatar">${c.emoji}</div><div style="flex:1"><b>${c.name}</b><br><small>Missed Voice Call - Today</small></div><button class="call-btn" onclick="makeCall('${c.name}')">Call</button></div>`).join('');
  } else {
    listHtml = `<div class="setting-row"><span>Profile: ${user}</span><button onclick="editProfile()">Edit</button></div><div class="setting-row"><span>Status: ${myStatus}</span><button onclick="setTab('status')">Change</button></div><div class="setting-row"><span>Notifications</span><button onclick="alert('Notifications are ON')">ON</button></div><div class="setting-row"><span>Privacy - Last Seen</span><button>Everyone</button></div><div class="setting-row"><span>Chats - Wallpaper</span><button>Default</button></div><div class="setting-row"><span>Storage</span><button>2.5 MB Used</button></div><div class="setting-row"><span>About - ConnectU v1.0</span><button>Info</button></div><div style="padding:15px"><button onclick="logout()" style="width:100%;padding:12px;background:#ea0038;color:white;border:none;border-radius:8px">Logout</button></div>`;
  }
  let chat = chats[active] || chats[0];
  let msgsHtml = (allMsgs[chat.name] || []).map(m => `<div class="msg ${m.me?'me':''}">${m.t.replace(/\n/g,'<br>')}${m.img?`<br><img src="${m.img}">`:''}<small>${m.me?'You - Now':'Now'} ${m.me?'✓✓':''}</small></div>`).join('');
  let emojiHtml = showEmoji ? `<div class="emoji-box">${['😀','😂','❤️','👍','👋','🔥','🎉','😢','🙏','😍','👏','😊'].map(e=>`<span onclick="addEmoji('${e}')">${e}</span>`).join('')}</div>` : '';
  app.innerHTML = `<div class="wa ${tab==='chats'?'show-list':''}" id="waBox">
  <div class="sidebar"><div class="side-head"><b>WhatsApp</b><span>New Chat +</span></div>
  <div class="tabs"><button class="${tab==='chats'?'active':''}" onclick="setTab('chats')">Chats</button><button class="${tab==='status'?'active':''}" onclick="setTab('status')">Status</button><button class="${tab==='calls'?'active':''}" onclick="setTab('calls')">Calls</button><button class="${tab==='settings'?'active':''}" onclick="setTab('settings')">Settings</button></div>
  <div class="search"><input placeholder="Search or start new chat - Press Enter" value="${searchText}" oninput="searchText=this.value;renderListOnly()" onkeydown="if(event.key==='Enter')addChat(this.value)"></div>
  <div class="chat-list" id="listArea">${listHtml}</div></div>
  <div class="chat-area"><div class="chat-head"><span class="back" onclick="back()">← Back</span><div class="avatar" style="width:38px;height:38px;font-size:18px">${chat.emoji}</div><div style="flex:1"><b>${chat.name}</b><br><small style="color:#00a884">online</small></div><span style="cursor:pointer" onclick="makeCall('${chat.name}')">📹</span><span style="cursor:pointer" onclick="makeCall('${chat.name}')">📞</span><span style="cursor:pointer" onclick="deleteChat()">🗑️</span></div>
  <div class="msgs" id="msgBox">${msgsHtml || '<p style="color:#8696a0;text-align:center">No messages yet. Say Hi!</p>'}</div>
  ${emojiHtml}
  <div class="input-bar"><button class="icon-btn" onclick="toggleEmoji()">😊</button><label class="icon-btn" style="display:flex;align-items:center;justify-content:center">📎<input type="file" accept="image/*" hidden onchange="sendImage(event)"></label><input id="mi" placeholder="Type a message" onkeydown="if(event.key==='Enter')send()"><button class="send-btn" onclick="send()">➤</button></div>
  </div></div>`;
  let mb = document.getElementById('msgBox'); if(mb) mb.scrollTop = mb.scrollHeight;
}
function renderListOnly(){ let v = document.querySelector('.search input').value; searchText = v; render(); }
function doLogin(){ let n=document.getElementById('n').value.trim(); if(!n) return alert('Please enter your name'); user=n; localStorage.setItem('wa_user',n); render(); }
function logout(){ localStorage.removeItem('wa_user'); user=''; render(); }
function setTab(t){ tab=t; render(); }
function openChat(i){ active=i; document.getElementById('waBox')?.classList.add('show-chat'); render(); }
function back(){ document.getElementById('waBox')?.classList.remove('show-chat'); render(); }
function addChat(v){ if(!v.trim()) return; if(!chats.find(c=>c.name.toLowerCase()===v.toLowerCase())){ chats.unshift({name:v,last:'New chat started',emoji:'👤',type:'person'}); allMsgs[v]=[]; } save(); searchText=''; render(); }
function toggleEmoji(){ showEmoji=!showEmoji; render(); }
function addEmoji(e){ let inp=document.getElementById('mi'); inp.value+=e; inp.focus(); }
function send(){
  let inp=document.getElementById('mi'); let t=inp.value.trim(); if(!t) return;
  let chat=chats[active]; let name=chat.name;
  if(!allMsgs[name]) allMsgs[name]=[];
  allMsgs[name].push({t:t,me:true}); chat.last=t; save(); render();
  let reply = smartReply(t, name, chat.type);
  setTimeout(()=>{ allMsgs[name].push({t:reply,me:false}); chat.last=reply; save(); render(); }, 900);
}
function sendImage(e){
  let file=e.target.files[0]; if(!file) return;
  let reader=new FileReader();
  reader.onload=function(){ let chat=chats[active]; let name=chat.name; allMsgs[name].push({t:'Sent a photo',img:reader.result,me:true}); chat.last='Photo'; save(); render(); setTimeout(()=>{ allMsgs[name].push({t:'Nice photo! 😍',me:false}); save(); render(); },900); };
  reader.readAsDataURL(file);
}
function addStatus(){ let v=document.getElementById('newStatus').value.trim(); if(!v) return; myStatus=v; statuses.unshift({name:'You',text:v,emoji:'👤'}); save(); render(); alert('Status Added!'); }
function editProfile(){ let n=prompt('Enter new name', user); if(n){ user=n; localStorage.setItem('wa_user',n); render(); } }
function makeCall(name){ alert('Calling ' + name + '... (Demo Call - Voice/Video Call UI)'); }
function deleteChat(){ if(confirm('Delete this chat?')){ let name=chats[active].name; delete allMsgs[name]; chats.splice(active,1); if(active>=chats.length) active=0; save(); render(); } }
render();
@media(max-width:750px){
.sidebar{width:100%;min-width:100%;display:flex}
.chat-area{display:none}
.wa.show-chat .sidebar{display:none}
.wa.show-chat .chat-area{display:flex}
.chat-head .back{display:block}
.msg{max-width:85%}
}

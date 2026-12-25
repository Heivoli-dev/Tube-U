#!/usr/bin/env python3
import socket,threading,webbrowser,secrets,re,json
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer
from urllib.parse import urlsplit,parse_qs
key=secrets.token_hex(4)
state=['',0]
style="""<!doctype html><meta charset=utf-8><meta name=viewport content="width=854"><title>Tube U</title><style>
body{background:#09162a;color:white;font:22px Helvetica,Arial;margin:4% auto;width:92%;max-width:980px}b{color:#48e4dc}header{font-size:38px;font-weight:bold;margin-bottom:26px}small{float:right;font-size:17px;color:#afd1e4;padding-top:14px}section{background:#152c48;border-radius:20px;padding:24px}input,button{box-sizing:border-box;font:22px Arial;border:0;border-radius:12px;padding:17px;margin:6px 0}input{width:100%}button{background:#48e4dc;color:#082338;font-weight:bold;cursor:pointer;margin-right:8px}button+button{background:#dcecff}p{color:#c1d9ef;line-height:1.45}iframe{width:100%;height:55vh;border:0}code{color:#48e4dc}</style>"""
remote=style+"""<header><small>GAMEPAD / 01</small>Tube <b>U</b></header><section>Quelle vidéo veux-tu voir ?
<form onsubmit="sendVideo();return false"><input id="v" placeholder="Lien YouTube ou identifiant vidéo" autocomplete="off"><button>▶ Lire sur le Mac</button><button type=button onclick="document.getElementById('v').value='M7lc1UVf-VE';sendVideo()">Tester une vidéo</button></form></section><p id="msg">Utilise les commandes du lecteur sur le Mac pour mettre en pause.</p>
<script>function sendVideo(){var x=new XMLHttpRequest();x.open('POST',location.pathname,true);x.onreadystatechange=function(){if(x.readyState==4)document.getElementById('msg').innerHTML=x.status==200?'Vidéo envoyée au Mac.': 'Envoi impossible. Vérifie le lien et la connexion.'};x.send(document.getElementById('v').value)}</script>"""
player=style+"""<header><small>LECTEUR / MAC</small>Tube <b>U</b></header><section>Sur la Wii U, ouvre le navigateur et saisis <code>ADDRESS</code></section><p id="info">En attente du GamePad… Les deux appareils doivent être sur le même Wi-Fi.</p><div id="screen"></div>
<script>let last=0;setInterval(async()=>{try{let [id,n]=await (await fetch('state')).json();if(n>last){last=n;document.getElementById('info').textContent='Si nécessaire, clique sur Lecture. Certaines vidéos refusent la lecture intégrée.';let frame=document.createElement('iframe');frame.allow='autoplay; fullscreen';frame.src='https://www.youtube.com/embed/'+id+'?autoplay=1';document.getElementById('screen').replaceChildren(frame)}}catch(e){}},800)</script>"""
def video(s):
 s=s.strip()
 if re.fullmatch('[a-zA-Z0-9_-]{11}',s):return s
 try:u=urlsplit(s if '://' in s else 'https://'+s)
 except ValueError:return
 if u.scheme not in ('http','https'):return
 if u.hostname=='youtu.be':v=u.path.strip('/')
 elif u.hostname in ('youtube.com','www.youtube.com','m.youtube.com'):
  if u.path=='/watch':v=parse_qs(u.query).get('v',[''])[0]
  elif u.path.startswith(('/shorts/','/embed/','/live/')):v=u.path.rstrip('/').split('/')[-1]
  else:return
 else:return
 if re.fullmatch('[a-zA-Z0-9_-]{11}',v):return v
class Handler(BaseHTTPRequestHandler):
 def log_message(self,*a):pass
 def reply(self,s,status=200):
  data=s.encode()
  self.send_response(status);self.send_header('Content-Type','text/html; charset=utf-8');self.send_header('Cache-Control','no-store');self.send_header('Content-Length',str(len(data)));self.end_headers();self.wfile.write(data)
 def do_GET(self):
  if self.path=='/'+key:self.reply(remote)
  elif self.client_address[0]=='127.0.0.1' and self.path=='/player':self.reply(player.replace('ADDRESS',address))
  elif self.client_address[0]=='127.0.0.1' and self.path=='/state':self.reply(json.dumps(state))
  else:self.reply('',404)
 def do_POST(self):
  if self.path!='/'+key:return self.reply('',404)
  size=self.headers.get('Content-Length','')
  if not re.fullmatch('[0-9]{1,4}',size):return self.reply('',400)
  v=video(self.rfile.read(int(size)).decode(errors='ignore'))
  if not v:return self.reply('',400)
  state[:]=[v,state[1]+1];self.reply('OK')
if __name__=='__main__':
 with socket.socket(socket.AF_INET,socket.SOCK_DGRAM) as sock:
  sock.connect(('192.0.2.1',80));ip=sock.getsockname()[0]
 with ThreadingHTTPServer(('',0),Handler) as server:
  port=server.server_port
  address=f'http://{ip}:{port}/{key}'
  print('Wii U :',address,'— Ctrl+C pour arrêter')
  webbrowser.open(f'http://127.0.0.1:{port}/player')
  try:server.serve_forever()
  except KeyboardInterrupt:pass

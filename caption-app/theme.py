import re
css = ("body{font:16px 'Trebuchet MS',sans-serif;color:#fff;max-width:640px;margin:auto;padding:24px;"
 "min-height:100vh;background:linear-gradient(135deg,#1a0b3b,#6a1b9a,#d6336c) fixed}"
 "h1{font-size:2.6rem;text-align:center;color:#ffd166}"
 "textarea,select,button{width:100%;font:inherit;padding:14px;margin:8px 0;box-sizing:border-box;border:0;border-radius:14px}"
 "button{background:linear-gradient(90deg,#ff8a00,#e52e71);color:#fff;font-weight:bold;cursor:pointer}"
 "button:hover{filter:brightness(1.15)}"
 "div{background:#fff;color:#231942;padding:18px;margin:16px 0;border-radius:18px;box-shadow:0 10px 25px #0006}"
 "div p{color:#8e24aa;font-weight:bold}")
s = open("app.c", encoding="utf-8").read()
s = re.sub(r"<style>.*?</style>", lambda m: "<style>" + css + "</style>", s, flags=re.S)
open("app.c", "w", encoding="utf-8").write(s)

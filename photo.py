html = ("<h1>&#128248; Caption Studio</h1>"
 "<p style='text-align:center'>1. Add a photo &bull; 2. Describe it &bull; 3. Pick a platform &bull; 4. Generate</p>"
 "<input type=file id=pic accept=image/* style='width:100%;margin:8px 0'>"
 "<img id=view alt='Your photo' hidden style='width:100%;max-height:360px;object-fit:contain;border-radius:18px'>"
 "<script>var v=document.getElementById('view');"
 "function show(u){v.src=u;v.hidden=false}"
 "var old=sessionStorage.getItem('pic');if(old)show(old);"
 "document.getElementById('pic').onchange=function(){var f=this.files[0];if(!f)return;"
 "var i=new Image();i.onload=function(){var k=Math.min(1,800/Math.max(i.width,i.height)),c=document.createElement('canvas');"
 "c.width=i.width*k;c.height=i.height*k;c.getContext('2d').drawImage(i,0,0,c.width,c.height);"
 "var u=c.toDataURL('image/jpeg',0.8);show(u);try{sessionStorage.setItem('pic',u)}catch(e){}};"
 "i.src=URL.createObjectURL(f)}</script>")
s = open("app.c", encoding="utf-8").read()
old = "<h1>Caption Studio</h1>"
assert old in s, "already applied"
open("app.c", "w", encoding="utf-8").write(s.replace(old, html))

import re
s = open("app.c", encoding="utf-8").read()
assert "id=pic" in s, "run photo.py first"
assert "cap[t].line[i]" in s, "run captions.py first"
assert "mobilenet" not in s, "already applied"

# remove emojis
s = re.sub("[ ]*[\u2600-\u27bf\ufe0f\U0001F000-\U0001FAFF]+", "", s)
for e in (r" \xE2\x9C\xA8", r" \xF0\x9F\x91\x87", "&#128248; "):
    s = s.replace(e, "")

# do not repeat the photo labels inside the caption
s = s.replace("add_safe(text); add(end[s][i]);",
              'if (strncmp(text, "Photo: ", 7)) add_safe(text); add(end[s][i]);')

# recognise the photo in the browser and fill the description
js = ("<script src=https://cdn.jsdelivr.net/npm/@tensorflow/tfjs@4.22.0/dist/tf.min.js></script>"
 "<script src=https://cdn.jsdelivr.net/npm/@tensorflow-models/mobilenet@2.1.1/dist/mobilenet.min.js></script>"
 "<script>(function(){var img=document.getElementById('view'),box=document.getElementsByName('text')[0];"
 "function read(){if(box.value&&box.value.indexOf('Photo: ')!==0)return;box.value='';"
 "box.placeholder='Reading your photo...';"
 "mobilenet.load().then(function(m){return m.classify(img)}).then(function(p){"
 "box.value='Photo: '+p.map(function(x){return x.className.split(',')[0]}).join(', ')})"
 ".catch(function(){box.placeholder='Could not read the photo. Type a description.'})}"
 "document.getElementById('pic').addEventListener('change',function(){box.value=''});"
 "img.addEventListener('load',read)})()</script>")
old = "</select><button>Generate</button></form>"
assert old in s
s = s.replace(old, old + js)
open("app.c", "w", encoding="utf-8").write(s)

more = {"travel": "seashore,sandbar,lakeside,alp,volcano,promontory,valley",
        "food": "pizza,cheeseburger,plate,burrito,ice cream,espresso,trifle",
        "technology": "laptop,notebook computer,monitor,computer keyboard,screen",
        "fitness": "dumbbell,barbell", "books": "bookshop,library,comic book",
        "college": "mortarboard,academic gown"}
out = []
for line in open("trends.txt", encoding="utf-8").read().splitlines():
    p = line.split("|")
    if len(p) == 3 and p[0] in more:
        p[1] += "," + more[p[0]]
    out.append("|".join(p))
open("trends.txt", "w", encoding="utf-8").write("\n".join(out) + "\n")
print("done")

data = {
 "travel": ["Passport mood: ON ✈️", "Found my new happy place 🌍", "Less scrolling, more strolling 🧳"],
 "food": ["Diet starts tomorrow 😋", "Warning: may cause serious cravings 🤤", "First the photo, then the feast 🍽️"],
 "technology": ["99 bugs later... it works! 🚀", "Turned chai into code ☕💻", "From idea to 'Run' button ⚡"],
 "fitness": ["Sweat now, shine later 💪", "Showed up even when the bed said no 🔥", "One more rep, one step ahead 🏋️"],
 "college": ["Attendance low, memories high 😄", "These are the days we'll miss 🎓", "Surviving on friends and canteen tea ☕"],
 "books": ["Just one more chapter... at 2 AM 📚", "Emotionally attached to fictional people 🥹", "This plot twist owes me sleep 🤯"],
 "general": ["Main character moment ✨", "Plot twist: it turned out great 🎉", "Saving this one forever 💫"],
}
rows = ",".join('{"%s",{%s}}' % (k, ",".join('"%s"' % c for c in v)) for k, v in data.items())
s = open("app.c", encoding="utf-8").read()
old = 'add("<div>"); add(start[s][i]); add_safe(text); add(end[s][i]);'
assert old in s, "already applied"
new = ('static const struct { const char *name, *line[3]; } cap[] = {' + rows + '};\n'
       '        int t = 0;\n'
       '        while (t < 6 && strcmp(cap[t].name, topic)) t++;\n'
       '        (void)start;\n'
       '        add("<div><b>"); add(cap[t].line[i]); add("</b><br>"); add_safe(text); add(end[s][i]);')
open("app.c", "w", encoding="utf-8").write(s.replace(old, new))

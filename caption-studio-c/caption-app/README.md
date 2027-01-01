# Caption Studio (C)
Describe a post, pick a platform, get 3 captions with hashtags.

    Linux/Mac:        gcc app.c -o app && ./app
    Windows (MinGW):  gcc app.c -o app.exe -lws2_32   then  app.exe
Run it from this folder, then open http://127.0.0.1:8080

How it works: keyword matching picks a topic from trends.txt; captions come from templates.
The hashtags are sample lists, not live trends. Edit trends.txt to update them.

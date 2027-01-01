/* Caption & Hashtag Generator - a tiny web app in pure C */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <winsock2.h>
#define CLOSE closesocket
#else
#include <arpa/inet.h>
#include <signal.h>
#include <sys/socket.h>
#include <unistd.h>
#define CLOSE close
#endif

#define BIG 32768
static char page[BIG];

static void add(const char *s) { strncat(page, s, BIG - strlen(page) - 1); }

static void add_safe(const char *s) {            /* HTML escaping */
    char c[2] = {0, 0};
    for (; *s; s++) {
        if (*s == '<') add("&lt;");
        else if (*s == '>') add("&gt;");
        else if (*s == '&') add("&amp;");
        else { c[0] = *s; add(c); }
    }
}

static int hex(int c) { return isdigit(c) ? c - '0' : tolower(c) - 'a' + 10; }

static void param(const char *q, const char *key, char *out, size_t max) {
    size_t n = 0, k = strlen(key);
    while (q && !(strncmp(q, key, k) == 0 && q[k] == '=')) {
        q = strchr(q, '&');
        if (q) q++;
    }
    if (q) for (q += k + 1; *q && *q != '&' && *q != ' ' && n + 1 < max; q++) {
        if (*q == '+') out[n++] = ' ';
        else if (*q == '%' && isxdigit((unsigned char)q[1]) && isxdigit((unsigned char)q[2])) {
            out[n++] = (char)(hex((unsigned char)q[1]) * 16 + hex((unsigned char)q[2]));
            q += 2;
        } else out[n++] = *q;
    }
    out[n] = 0;
}

/* count how many comma-separated keywords appear as words in the text */
static int score(const char *text, char *keys) {
    int hits = 0;
    for (char *k = strtok(keys, ","); k; k = strtok(NULL, ","))
        for (const char *p = strstr(text, k); p; p = strstr(p + 1, k))
            if (p == text || !isalnum((unsigned char)p[-1])) { hits++; break; }
    return hits;
}

/* trends.txt line: topic|keywords|hashtags */
static void find_topic(const char *text, char *topic, char *tags) {
    char line[1024], low[2048];
    int best = 0;
    size_t i;
    for (i = 0; text[i] && i < sizeof low - 1; i++) low[i] = (char)tolower((unsigned char)text[i]);
    low[i] = 0;
    strcpy(topic, "general");
    strcpy(tags, "#instadaily #explore #community #newpost");
    FILE *f = fopen("trends.txt", "r");
    if (!f) return;
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        char *name = strtok(line, "|"), *keys = strtok(NULL, "|"), *h = strtok(NULL, "|");
        if (!name || !keys || !h) continue;
        int s = score(low, keys);
        if (s > best) {
            best = s;
            snprintf(topic, 64, "%s", name);
            snprintf(tags, 512, "%s", h);
        }
    }
    fclose(f);
}

static void build(const char *query) {
    char text[2048] = "", site[32] = "", topic[64], tags[512];
    param(query, "text", text, sizeof text);
    param(query, "site", site, sizeof site);
    int s = !strcmp(site, "youtube") ? 1 : !strcmp(site, "linkedin") ? 2 : 0;
    const char *start[3][3] = {
        {"POV: ", "Saving this moment: ", "Little things, big mood: "},
        {"Watch this: ", "You won't want to skip this: ", "New video: "},
        {"Excited to share: ", "A step forward: ", "What I learned: "}};
    const char *end[3][3] = {
        {" \xE2\x9C\xA8", " Tag someone who gets it!", " Thoughts? \xF0\x9F\x91\x87"},
        {" | Full video", " | Subscribe for more", " | Tell us in the comments"},
        {" I'd love your feedback.", " Here's to learning by doing.", " What would you add?"}};

    page[0] = 0;
    add("<!doctype html><meta charset=utf-8><meta name=viewport content='width=device-width'>"
        "<title>Caption Studio</title><style>body{font:16px sans-serif;background:#f3eefc;color:#231942;"
        "max-width:640px;margin:auto;padding:20px}textarea,select,button{width:100%;font:inherit;"
        "padding:10px;margin:6px 0;box-sizing:border-box}button{background:#5a2ea6;color:#fff;border:0}"
        "div{background:#fff;padding:14px;margin:10px 0;border-left:6px solid #5a2ea6}</style>"
        "<h1>Caption Studio</h1><form><textarea name=text rows=4 maxlength=500 required "
        "placeholder='Describe your post'>");
    add_safe(text);
    add("</textarea><select name=site>");
    const char *ids[] = {"instagram", "youtube", "linkedin"};
    for (int i = 0; i < 3; i++) {
        char o[96];
        snprintf(o, sizeof o, "<option value=%s%s>%s</option>", ids[i], i == s ? " selected" : "", ids[i]);
        add(o);
    }
    add("</select><button>Generate</button></form>");
    if (!*text) return;
    find_topic(text, topic, tags);
    add("<p>Detected topic: <b>"); add_safe(topic); add("</b></p>");
    for (int i = 0; i < 3; i++) {
        add("<div>"); add(start[s][i]); add_safe(text); add(end[s][i]);
        add("<p>"); add_safe(tags); add("</p></div>");
    }
}

int main(void) {
#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);
#else
    signal(SIGPIPE, SIG_IGN);
#endif
    int server = (int)socket(AF_INET, SOCK_STREAM, 0), yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (const char *)&yes, sizeof yes);
    struct sockaddr_in a = {0};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (bind(server, (struct sockaddr *)&a, sizeof a) || listen(server, 8)) {
        puts("Port 8080 is busy");
        return 1;
    }
    puts("Open http://127.0.0.1:8080");
    fflush(stdout);
    for (;;) {
        static char req[16384];
        int c = (int)accept(server, NULL, NULL), n = 0, r;
        if (c < 0) continue;
        req[0] = 0;
        while (n < (int)sizeof req - 1 && (r = recv(c, req + n, sizeof req - 1 - n, 0)) > 0) {
            req[n += r] = 0;
            if (strstr(req, "\r\n\r\n")) break;
        }
        req[strcspn(req, "\r\n")] = 0;
        char *q = strchr(req, '?');
        build(q ? q + 1 : NULL);
        const char *head = "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\n\r\n";
        send(c, head, (int)strlen(head), 0);
        send(c, page, (int)strlen(page), 0);
        CLOSE(c);
    }
}

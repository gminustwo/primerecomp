// RetroAchievements' login from a phone (the Achievements tab's "Log in with your phone", runtime/ui/achievements_ui.mm).
// A controller's on-screen keyboard is slow for a password and has few symbols: while the tab shows its QR code, this
// computer serves a small login page on its local network. The phone's camera opens it, the player types the name and
// password there (the phone's own keyboard, its saved passwords), and they come to the game, which logs in as the
// tab's own fields do (ra_login, runtime/retroach.c). RetroAchievements has no way to approve a device from a phone:
// its OAuth (2026-12) grants only reading the site's data, behind a switch, and the API achievements go to doesn't take
// its tokens.
//
// The password doesn't cross the network as typed: the code's address carries, after "#", a one-time key (64 random
// bytes) that browsers never send; the page XORs the password (padded to 64 bytes) with it before sending it. One code,
// one try: whatever comes back, the next try needs the new code the tab then shows. The page is only at the code's
// random path, only while the tab shows the code (5 minutes at most), and gone once logged in. The log never has the
// account's name, the password or this computer's address.
//
// The code's address: this computer's on the home network. Not simply the one its route out uses - with a VPN
// connected (NordVPN, 2026-12-09) that's the VPN's, which a phone can't reach - but the best of its adapters': up, with
// a gateway, Wi-Fi or Ethernet, a home network's range (192.168.x.x first), not a VPN's or virtual machine's
// (lan_candidates). Pressing the row again while the code is shown moves to the next address.
//
// Windows may ask the first time whether PrimeRecomp may use the network (its firewall): the tab says so.
// Test runs with a stand-in server (LARECOMP_RA_HOST) serve it on this computer only (127.0.0.1): no firewall question.
#ifdef _WIN32
#ifndef _CRT_RAND_S
#define _CRT_RAND_S  // (rand_s: the system's random numbers; the Makefile defines it too)
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
typedef SOCKET sock_t;
#define BAD_SOCK INVALID_SOCKET
#define sock_close closesocket
#else
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int sock_t;
#define BAD_SOCK (-1)
#define sock_close close
#endif
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../third_party/qrcodegen/qrcodegen.h"
#include "retroach.h"
#include "rt.h"

#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0  // (Windows has no SIGPIPE; macOS: SO_NOSIGPIPE on the socket instead)
#endif

#define PAD_LEN 64      // the one-time key: the longest password the page can send (bytes, UTF-8)
#define SECRET_LEN 16   // the page's random path
#define CODE_SECS 300   // a code works this long
#define UNSEEN_SECS 3   // the tab not drawn this long (closed, another tab): stopped
#define PAGE_PORT 45371 // the page's port, the same each time (taken: any): browsers keep saved logins by address and
                        // port, so one saved at the first login is offered at the next (user 2026-12-09: Chrome wouldn't
                        // fill the RetroAchievements one - it's retroachievements.org's, not this address's)
#define NS 1000000000ull

static pthread_mutex_t p_lock = PTHREAD_MUTEX_INITIALIZER;
static RaPhone p_st;
static bool p_running, p_stop, p_next;  // (p_next: the row pressed again - the next address)
static uint64_t p_seen;  // when the tab last asked (ra_phone_status)

_Static_assert(sizeof p_st.qr >= qrcodegen_BUFFER_LEN_MAX, "RaPhone.qr holds qrcodegen's largest code");

static void set_phone(int state, const char *msg) {
    pthread_mutex_lock(&p_lock);
    p_st.state = state;
    if (msg) snprintf(p_st.msg, sizeof p_st.msg, "%s", msg);
    pthread_mutex_unlock(&p_lock);
}

// ------------------------------------------------------------------ small helpers
static bool random_bytes(uint8_t *b, size_t n) {
#ifdef _WIN32
    for (size_t i = 0; i < n; i++) {
        unsigned int v;
        if (rand_s(&v)) return false;
        b[i] = (uint8_t)v;
    }
    return true;
#else
    FILE *f = fopen("/dev/urandom", "rb");
    if (!f) return false;
    bool ok = fread(b, 1, n, f) == n;
    fclose(f);
    return ok;
#endif
}

static void b64url(const uint8_t *b, size_t n, char *out) {  // (no padding: the page adds it back)
    static const char k[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    size_t o = 0;
    uint32_t acc = 0;
    int bits = 0;
    for (size_t i = 0; i < n; i++) {
        acc = acc << 8 | b[i], bits += 8;
        while (bits >= 6) bits -= 6, out[o++] = k[(acc >> bits) & 63];
    }
    if (bits) out[o++] = k[(acc << (6 - bits)) & 63];
    out[o] = 0;
}

static int hexv(int c) {
    return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
}

// A form field's value (application/x-www-form-urlencoded) into out; false: not there
static bool form_field(const char *body, const char *name, char *out, size_t cap) {
    size_t nl = strlen(name);
    for (const char *p = body; p && *p;) {
        const char *end = strchr(p, '&');
        if (!end) end = p + strlen(p);
        if ((size_t)(end - p) > nl && !strncmp(p, name, nl) && p[nl] == '=') {
            size_t o = 0;
            for (const char *c = p + nl + 1; c < end && o + 1 < cap; c++) {
                if (*c == '+') out[o++] = ' ';
                else if (*c == '%' && end - c >= 3 && hexv(c[1]) >= 0 && hexv(c[2]) >= 0)
                    out[o++] = (char)(hexv(c[1]) << 4 | hexv(c[2])), c += 2;
                else out[o++] = *c;
            }
            out[o] = 0;
            return true;
        }
        p = *end ? end + 1 : end;
    }
    return false;
}

static void json_str(char *out, size_t cap, const char *s) {
    size_t o = 0;
    for (; *s && o + 8 < cap; s++) {
        unsigned char c = (unsigned char)*s;
        if (c == '"' || c == '\\') out[o++] = '\\', out[o++] = (char)c;
        else if (c < 0x20) o += (size_t)snprintf(out + o, cap - o, "\\u%04x", c);
        else out[o++] = (char)c;
    }
    out[o] = 0;
}

// The address this computer's route out uses (a UDP socket "connected" to an address no one has - 192.0.2.1, kept for
// documentation - sends nothing; it only picks the way). 0: none.
static uint32_t route_ip(void) {
    sock_t s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == BAD_SOCK) return 0;
    struct sockaddr_in a, me;
    memset(&a, 0, sizeof a), memset(&me, 0, sizeof me);
    a.sin_family = AF_INET;
    a.sin_port = htons(9);
    a.sin_addr.s_addr = htonl(0xC0000201u);
    socklen_t ml = sizeof me;
    bool ok = connect(s, (struct sockaddr *)&a, sizeof a) == 0 && getsockname(s, (struct sockaddr *)&me, &ml) == 0;
    sock_close(s);
    return ok ? ntohl(me.sin_addr.s_addr) : 0;
}

static bool usable_ip(uint32_t ip) {  // (not none, loopback or self-assigned)
    return ip && ip >> 24 != 127 && ip >> 16 != 0xA9FE && ip >> 28 < 14;
}

static int range_score(uint32_t ip) {  // home networks' ranges first; carrier / Tailscale's shared range last
    if (ip >> 16 == 0xC0A8) return 3;                       // 192.168.x.x
    if (ip >> 24 == 10 || ip >> 20 == 0xAC1) return 1;      // 10.x.x.x, 172.16-31.x.x
    if (ip >> 22 == (100u << 2 | 1)) return -2;             // 100.64-127.x.x
    return 0;
}

// A VPN's, a virtual machine's or another adapter a phone can't reach through (its name or description, any case)
static bool virtual_adapter(const char *name) {
    static const char *const k[] = {"vpn", "tap-", "tap ", "tun", "wintun", "wireguard", "nordlynx", "virtual",
                                    "hyper-v", "vethernet", "vmware", "virtualbox", "vbox", "loopback", "bluetooth",
                                    "zerotier", "tailscale", "hamachi", "docker", "wsl", "npcap", "pseudo"};
    char low[512];
    size_t n = 0;
    for (; name && name[n] && n + 1 < sizeof low; n++) low[n] = (char)(name[n] >= 'A' && name[n] <= 'Z' ? name[n] | 0x20 : name[n]);
    low[n] = 0;
    for (size_t i = 0; i < sizeof k / sizeof *k; i++)
        if (strstr(low, k[i])) return true;
    return false;
}

typedef struct {
    uint32_t ip;
    int score;
    bool virt;  // a VPN's, a virtual machine's (virtual_adapter)
} Cand;

static void add_cand(Cand *c, int *n, int cap, uint32_t ip, int score, bool virt) {
    if (!usable_ip(ip)) return;
    for (int i = 0; i < *n; i++)
        if (c[i].ip == ip) {
            if (score > c[i].score) c[i].score = score;
            c[i].virt = c[i].virt && virt;
            return;
        }
    if (*n < cap) c[*n].ip = ip, c[*n].score = score, c[*n].virt = virt, (*n)++;
}

// This computer's addresses a phone on its network might reach, best first (see the top). 0: none - no network.
static int lan_candidates(uint32_t *out, int cap) {
    Cand c[16];
    int n = 0;
#ifdef _WIN32
    ULONG len = 16384;
    IP_ADAPTER_ADDRESSES *aa = NULL;
    for (int tries = 0; tries < 3; tries++) {
        aa = (IP_ADAPTER_ADDRESSES *)malloc(len);
        ULONG r = aa ? GetAdaptersAddresses(AF_INET, GAA_FLAG_INCLUDE_GATEWAYS | GAA_FLAG_SKIP_ANYCAST |
                                                         GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, NULL, aa, &len)
                     : ERROR_NOT_ENOUGH_MEMORY;
        if (r == NO_ERROR) break;
        free(aa), aa = NULL;
        if (r != ERROR_BUFFER_OVERFLOW) break;
    }
    for (IP_ADAPTER_ADDRESSES *a = aa; a; a = a->Next) {
        if (a->OperStatus != IfOperStatusUp || a->IfType == IF_TYPE_SOFTWARE_LOOPBACK || a->IfType == IF_TYPE_TUNNEL ||
            a->IfType == IF_TYPE_PPP)
            continue;
        char name[256] = "", desc[256] = "";
        if (a->FriendlyName) WideCharToMultiByte(CP_UTF8, 0, a->FriendlyName, -1, name, sizeof name, NULL, NULL);
        if (a->Description) WideCharToMultiByte(CP_UTF8, 0, a->Description, -1, desc, sizeof desc, NULL, NULL);
        bool virt = virtual_adapter(name) || virtual_adapter(desc);
        int score = (a->FirstGatewayAddress ? 4 : 0) +
                    (a->IfType == IF_TYPE_IEEE80211 || a->IfType == IF_TYPE_ETHERNET_CSMACD ? 2 : 0) - (virt ? 8 : 0);
        for (IP_ADAPTER_UNICAST_ADDRESS *u = a->FirstUnicastAddress; u; u = u->Next) {
            if (!u->Address.lpSockaddr || u->Address.lpSockaddr->sa_family != AF_INET) continue;
            uint32_t ip = ntohl(((struct sockaddr_in *)u->Address.lpSockaddr)->sin_addr.s_addr);
            add_cand(c, &n, 16, ip, score + range_score(ip), virt);
        }
    }
    free(aa);
#else
    struct ifaddrs *ifs = NULL;
    if (getifaddrs(&ifs) == 0) {
        static const char *const vprefix[] = {"tun", "tap", "wg", "utun", "ppp", "docker", "br-", "veth", "virbr",
                                              "vmnet", "vboxnet", "zt", "tailscale", "ipsec", "gif", "stf", "awdl",
                                              "llw", "bridge", "anpi", "nordlynx", "proton"};
        for (struct ifaddrs *i = ifs; i; i = i->ifa_next) {
            if (!i->ifa_addr || i->ifa_addr->sa_family != AF_INET || !(i->ifa_flags & IFF_UP) ||
                (i->ifa_flags & IFF_LOOPBACK))
                continue;
            const char *nm = i->ifa_name ? i->ifa_name : "";
            bool virt = (i->ifa_flags & IFF_POINTOPOINT) != 0;
            for (size_t k = 0; k < sizeof vprefix / sizeof *vprefix; k++)
                if (!strncmp(nm, vprefix[k], strlen(vprefix[k]))) virt = true;
            bool lan = !strncmp(nm, "wl", 2) || !strncmp(nm, "en", 2) || !strncmp(nm, "eth", 3);
            uint32_t ip = ntohl(((struct sockaddr_in *)i->ifa_addr)->sin_addr.s_addr);
            add_cand(c, &n, 16, ip, (lan ? 2 : 0) - (virt ? 8 : 0) + range_score(ip), virt);
        }
        freeifaddrs(ifs);
    }
#endif
    uint32_t r = route_ip();  // (the way out: a tie-break, and the only one found if the lists gave none)
    for (int i = 0; i < n; i++)
        if (c[i].ip == r) c[i].score += 1;
    if (!n) add_cand(c, &n, 16, r, 0, false);
    for (int i = 1; i < n; i++)  // (best first; equal ones as found)
        for (int j = i; j > 0 && c[j].score > c[j - 1].score; j--) {
            Cand t = c[j];
            c[j] = c[j - 1], c[j - 1] = t;
        }
    // (a VPN's or virtual machine's never works for a phone: left out when there's any other - user 2026-12-09, a
    // second press had moved the code to NordVPN's)
    bool any_real = false;
    for (int i = 0; i < n; i++) any_real |= !c[i].virt;
    int k = 0;
    for (int i = 0; i < n && k < cap; i++)
        if (!c[i].virt || !any_real) out[k++] = c[i].ip;
    return k;
}

static void ip_text(uint32_t ip, char *out, size_t cap) {
    snprintf(out, cap, "%u.%u.%u.%u", ip >> 24, ip >> 16 & 255, ip >> 8 & 255, ip & 255);
}

// ------------------------------------------------------------------ HTTP (one request per connection)
static void send_all(sock_t c, const char *d, size_t n) {
    while (n) {
        int k = send(c, d, (int)n, MSG_NOSIGNAL);
        if (k <= 0) return;
        d += k, n -= (size_t)k;
    }
}

static void reply(sock_t c, int status, const char *type, const char *body) {
    const char *what = status == 200 ? "OK" : status == 404 ? "Not Found" : status == 405 ? "Method Not Allowed"
                                                                                      : "Bad Request";
    char h[400];
    size_t n = strlen(body);
    int hl = snprintf(h, sizeof h, "HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %lu\r\nCache-Control: no-store\r\n"
                      "Referrer-Policy: no-referrer\r\nX-Content-Type-Options: nosniff\r\nConnection: close\r\n\r\n",
                      status, what, type, (unsigned long)n);
    send_all(c, h, (size_t)hl);
    send_all(c, body, n);
}

static bool name_is(const char *a, const char *b, size_t n) {  // (a header's name, any case)
    for (size_t i = 0; i < n; i++)
        if ((a[i] | 0x20) != (b[i] | 0x20)) return false;
    return true;
}

// One request, whole within 5 s and 8 KB: its method, path and body (in buf). False: none.
static bool read_request(sock_t c, char *buf, size_t cap, char **method, char **path, char **body) {
    size_t n = 0, want = 0;
    char *hend = NULL;
    uint64_t until = plat_now_ns() + 5 * NS;
    while (!hend || n < want) {
        if (n + 1 >= cap || plat_now_ns() >= until) return false;
        fd_set rs;
        FD_ZERO(&rs);
        FD_SET(c, &rs);
        struct timeval tv = {0, 200000};
        int sr = select((int)c + 1, &rs, NULL, NULL, &tv);
        if (sr < 0) return false;
        if (sr == 0) continue;
        int k = recv(c, buf + n, (int)(cap - 1 - n), 0);
        if (k <= 0) return false;
        n += (size_t)k;
        buf[n] = 0;
        if (!hend && (hend = strstr(buf, "\r\n\r\n")) != NULL) {
            unsigned long clen = 0;
            for (char *l = strstr(buf, "\r\n"); l && l < hend; l = strstr(l + 2, "\r\n"))
                if (name_is(l + 2, "content-length:", 15)) clen = strtoul(l + 17, NULL, 10);
            if (clen > cap / 2) return false;
            want = (size_t)(hend - buf) + 4 + clen;
        }
    }
    buf[want] = 0;
    *body = hend + 4;
    *hend = 0;
    char *sp1 = strchr(buf, ' '), *sp2 = sp1 ? strchr(sp1 + 1, ' ') : NULL;
    if (!sp2) return false;
    *sp1 = *sp2 = 0;
    *method = buf, *path = sp1 + 1;
    return true;
}

// The page: in the pause screens' colors (runtime/ui/theme.h). The key is read from the address and taken out of it
// (and the browser's history) at once.
static const char k_page[] =
    "<!DOCTYPE html>\n<html lang=\"en\"><head><meta charset=\"utf-8\">\n"
    "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\"><meta name=\"robots\" content=\"noindex\">\n"
    "<title>PrimeRecomp: log in to RetroAchievements</title>\n<style>\n"
    "body{margin:0;background:#050608;color:#fff2d6;font:17px/1.45 system-ui,-apple-system,\"Segoe UI\",Roboto,sans-serif}\n"
    "main{max-width:30em;margin:0 auto;padding:22px 18px 40px}\n"
    ".k{color:#e09e66;font-size:13px;letter-spacing:.12em;text-transform:uppercase;margin:0}\n"
    "h1{color:#ffcc6b;font-size:23px;margin:4px 0 14px}\np{margin:0 0 14px}\n"
    "label{display:block;color:#e09e66;font-size:13px;letter-spacing:.1em;text-transform:uppercase;margin:16px 0 6px}\n"
    "input{box-sizing:border-box;width:100%;padding:12px;font-size:18px;color:#fff2d6;background:#1d0b03;"
    "border:1.5px solid #ff8024;border-radius:0}\ninput:focus{outline:none;border-color:#ffcc6b}\n"
    "button{margin-top:22px;width:100%;padding:14px;font-size:18px;font-weight:600;letter-spacing:.1em;"
    "text-transform:uppercase;color:#ffcc6b;background:#4d1c08;border:1.5px solid #ffcc6b;border-radius:0}\n"
    "button:disabled,input:disabled{opacity:.45}\n#s{margin-top:18px;min-height:1.5em;color:#ffcc6b;font-weight:600}\n"
    ".f{color:#e09e66;font-size:14px;margin-top:26px}\na{color:#ffcc6b}\n</style></head><body><main>\n"
    "<p class=\"k\">PrimeRecomp</p>\n<h1>Log in to RetroAchievements</h1>\n"
    "<p>Your name and password go to PrimeRecomp on your computer, which logs in to retroachievements.org once and keeps "
    "only a login token, never your password.</p>\n"
    "<form id=\"f\">\n<label for=\"u\">Username</label>\n"
    "<input id=\"u\" name=\"username\" autocomplete=\"username\" autocapitalize=\"off\" autocorrect=\"off\" "
    "spellcheck=\"false\" maxlength=\"63\" required>\n<label for=\"p\">Password</label>\n"
    "<input id=\"p\" name=\"password\" type=\"password\" autocomplete=\"current-password\" required>\n"
    "<button id=\"b\">Log in</button>\n</form>\n<p id=\"s\" role=\"status\"></p>\n"
    "<p class=\"f\">Your browser may call this page not secure: the game serves it on your own network, not the "
    "internet, and your password is scrambled before it's sent, with a key only the code on your screen holds.<br><br>"
    "Saved passwords: your browser offers the ones saved for this page's address, and RetroAchievements' is saved for "
    "retroachievements.org, so copy it from your password manager and paste it here. Once you're logged in, your "
    "browser may offer to save it for this page too, for next time.<br><br>"
    "No account yet? Make one at <a href=\"https://retroachievements.org\" rel=\"noreferrer\">retroachievements.org</a>, "
    "then come back here.</p>\n</main>\n<script>\n"
    "(function(){\n"
    "var f=document.getElementById('f'),u=document.getElementById('u'),p=document.getElementById('p'),"
    "b=document.getElementById('b'),s=document.getElementById('s'),key=null;\n"
    "try{var h=location.hash.slice(1).replace(/-/g,'+').replace(/_/g,'/');"
    "if(h){var t=atob(h+'==='.slice((h.length+3)%4));key=new Uint8Array(t.length);"
    "for(var i=0;i<t.length;i++)key[i]=t.charCodeAt(i);}}catch(e){key=null;}\n"
    "if(history.replaceState)history.replaceState(null,'',location.pathname);\n"
    "function say(t,end){s.textContent=t;if(end){u.disabled=p.disabled=b.disabled=true;}}\n"
    "function shut(){u.disabled=p.disabled=true;}\n"
    "if(!key||key.length!==64){say('Open this page from the code on your screen: scan it with your camera.',true);return;}\n"
    "f.addEventListener('submit',function(e){\n"
    "e.preventDefault();\n"
    "var pw=new TextEncoder().encode(p.value);\n"
    "if(pw.length>key.length){say('That password is too long for this page: type it in the game instead.');return;}\n"
    "var x='';for(var i=0;i<key.length;i++){var v=(i<pw.length?pw[i]:0)^key[i];x+=(v<16?'0':'')+v.toString(16);}\n"
    "key=null;b.disabled=true;say('Logging in...');\n"
    "var r=new XMLHttpRequest();r.open('POST',location.pathname);\n"
    "r.setRequestHeader('Content-Type','application/x-www-form-urlencoded');r.timeout=120000;\n"
    "r.onload=function(){var j=null;try{j=JSON.parse(r.responseText);}catch(e){}\n"
    // (logged in: the form goes - browsers take a form gone after its request as a login that worked, and offer to
    // save it; turned down: the password field emptied, nothing to save)
    "if(j&&j.ok){f.style.display='none';s.textContent=j.msg;return;}\n"
    "p.value='';shut();say(j&&j.msg?j.msg:'The game sent back an answer this page can not read.');};\n"
    "r.onerror=r.ontimeout=function(){p.value='';shut();say('No answer from the game: is it still showing the code?');};\n"
    "r.send('u='+encodeURIComponent(u.value.trim())+'&p='+x);\n"
    "});\n})();\n</script></body></html>\n";

// ------------------------------------------------------------------ the thread: while the code is shown
// A login the phone sent (body: u, the name; p, the password XORed with the key, 64 bytes as hex): sent to
// RetroAchievements, the outcome back to the phone. True: logged in.
static bool phone_login(sock_t c, const char *body, const uint8_t *pad, char *tab_msg, size_t tab_cap) {
    char user[64] = "", hex[2 * PAD_LEN + 8] = "", pass[PAD_LEN + 1], msg[400], js[460], out[520];
    bool got = form_field(body, "u", user, sizeof user) && form_field(body, "p", hex, sizeof hex) &&
               strlen(hex) == 2 * PAD_LEN && user[0];
    for (int i = 0; got && i < PAD_LEN; i++) {
        int hi = hexv(hex[2 * i]), lo = hexv(hex[2 * i + 1]);
        if (hi < 0 || lo < 0) got = false;
        else pass[i] = (char)((hi << 4 | lo) ^ pad[i]);
    }
    pass[got ? PAD_LEN : 0] = 0;  // (the password ends at its first zero: the padding)
    memset(hex, 0, sizeof hex);
    bool ok = false;
    tab_msg[0] = 0;
    if (!got || !pass[0]) {
        LOG("[retroachievements] phone login: what the phone sent didn't read as a login\n");
        snprintf(msg, sizeof msg, "That didn't come through whole. Scan the new code on your screen.");
    } else {
        LOG("[retroachievements] phone login: the login came from the phone\n");
        set_phone(RA_PHONE_LOGGING_IN, "");
        unsigned n = ra_login(user, pass);
        memset(pass, 0, sizeof pass);
        char why[300] = "";
        int r = 0;
        for (uint64_t until = plat_now_ns() + 100 * NS; n && !(r = ra_login_outcome(n, why, sizeof why)) &&
                                                         plat_now_ns() < until;)
            plat_sleep_until_ns(plat_now_ns() + NS / 10);
        ok = r > 0;
        if (ok) snprintf(msg, sizeof msg, "Logged in. The achievements you earn in PrimeRecomp go to your "
                                          "RetroAchievements account now. You can close this page.");
        else {
            snprintf(tab_msg, tab_cap, "%s", why[0] ? why : "No answer from RetroAchievements.");
            snprintf(msg, sizeof msg, "%s Scan the new code on your screen.", tab_msg);
        }
    }
    memset(pass, 0, sizeof pass);
    memset(user, 0, sizeof user);
    json_str(js, sizeof js, msg);
    snprintf(out, sizeof out, "{\"ok\":%s,\"msg\":\"%s\"}", ok ? "true" : "false", js);
    reply(c, 200, "application/json; charset=utf-8", out);
    return ok;
}

static void *phone_thread(void *arg) {
    (void)arg;
#ifdef _WIN32
    WSADATA wd;
    WSAStartup(MAKEWORD(2, 2), &wd);
#endif
    const char *test = getenv("LARECOMP_RA_HOST");
    bool local = test && *test;
    // (a test: 127.0.0.1 first, then this computer's own - only to see which the code would show: it listens on
    // 127.0.0.1 alone)
    uint32_t ips[8];
    int nips = local ? 1 + lan_candidates(ips + 1, 7) : lan_candidates(ips, 8), pick = 0;
    if (local) ips[0] = 0x7F000001u;
    uint32_t route = route_ip();
    char ip[48];
    const char *fail = NULL, *why = NULL;
    sock_t ls = BAD_SOCK;
    int port = 0;
    if (!nips) {
        fail = "This computer isn't on a network: connect it to your router or Wi-Fi, the same one as your phone.";
        why = "no network";
    } else {
        struct sockaddr_in a;
        memset(&a, 0, sizeof a);
        a.sin_family = AF_INET;
        a.sin_addr.s_addr = htonl(local ? INADDR_LOOPBACK : INADDR_ANY);
        a.sin_port = htons(PAGE_PORT);
        socklen_t al = sizeof a;
        ls = socket(AF_INET, SOCK_STREAM, 0);
#ifndef _WIN32
        int one = 1;  // (the last code's connections still closing don't keep the port; Windows doesn't need it)
        if (ls != BAD_SOCK) setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
#endif
        if (ls != BAD_SOCK && bind(ls, (struct sockaddr *)&a, sizeof a) != 0) {  // (taken: any port)
            LOG("[retroachievements] phone login: port %d is taken: another\n", PAGE_PORT);
            a.sin_port = 0;
        }
        if (ls == BAD_SOCK || (a.sin_port == 0 && bind(ls, (struct sockaddr *)&a, sizeof a)) || listen(ls, 4) ||
            getsockname(ls, (struct sockaddr *)&a, &al)) {
            fail = "The login page couldn't be opened on this computer.";
            why = "couldn't listen";
        } else {
            port = ntohs(a.sin_port);
        }
    }
    static uint8_t qr[qrcodegen_BUFFER_LEN_MAX], tmp[qrcodegen_BUFFER_LEN_MAX];
    uint8_t pad[PAD_LEN], secret[SECRET_LEN];
    char path[40] = "";
    bool fresh = true;  // a new code wanted
    int opened = 0, strays = 0, odd = 0;
    uint64_t deadline = 0;
    if (!fail) LOG("[retroachievements] phone login: the page is up on port %d (%s), for %d minutes at most; %d "
                   "address%s of this computer to show, the first %s\n", port,
                   local ? "this computer only: a test" : "the local network", CODE_SECS / 60, nips, nips == 1 ? "" : "es",
                   ips[0] == route ? "the one its route out uses" : "not the one its route out uses (a VPN's?)");
    while (!fail && !why) {
        if (fresh) {  // a new code: a new path, a new key
            fresh = false;
            ip_text(ips[pick], ip, sizeof ip);
            char sk[32], pk[96], url[256];
            if (!random_bytes(secret, sizeof secret) || !random_bytes(pad, sizeof pad)) {
                fail = "This computer gave no random numbers for the code.", why = "no random numbers";
                break;
            }
            b64url(secret, sizeof secret, sk);
            b64url(pad, sizeof pad, pk);
            snprintf(path, sizeof path, "/%s", sk);
            snprintf(url, sizeof url, "http://%s:%d/%s#%s", ip, port, sk, pk);
            bool ok = qrcodegen_encodeText(url, tmp, qr, qrcodegen_Ecc_LOW, qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX,
                                           qrcodegen_Mask_AUTO, true);
            memset(url, 0, sizeof url), memset(pk, 0, sizeof pk), memset(tmp, 0, sizeof tmp);
            if (!ok) {
                fail = "The code couldn't be made.", why = "no code";
                break;
            }
            pthread_mutex_lock(&p_lock);
            memcpy(p_st.qr, qr, sizeof qr);
            p_st.size = qrcodegen_getSize(qr);
            snprintf(p_st.where, sizeof p_st.where, "%s", ip);
            p_st.where_n = pick + 1, p_st.where_count = nips;
            p_st.state = RA_PHONE_WAITING;
            pthread_mutex_unlock(&p_lock);
            memset(qr, 0, sizeof qr);
            deadline = plat_now_ns() + CODE_SECS * NS;
        }
        uint64_t now = plat_now_ns();
        pthread_mutex_lock(&p_lock);
        bool stop = p_stop, next = p_next;
        p_next = false;
        uint64_t seen = p_seen;
        p_st.secs_left = now < deadline ? (int)((deadline - now + NS - 1) / NS) : 0;
        pthread_mutex_unlock(&p_lock);
        if (stop) { why = "stopped"; break; }
        if (now >= deadline) { why = "the code ran out"; break; }
        if (now > seen + UNSEEN_SECS * NS) { why = "the tab was closed"; break; }
        if (next) {  // (the row pressed again: a new code, for the next address if there's another)
            pick = (pick + 1) % nips, fresh = true;
            LOG("[retroachievements] phone login: a new code, address %d of %d\n", pick + 1, nips);
            continue;
        }

        fd_set rs;
        FD_ZERO(&rs);
        FD_SET(ls, &rs);
        struct timeval tv = {0, 250000};
        if (select((int)ls + 1, &rs, NULL, NULL, &tv) <= 0) continue;
        sock_t c = accept(ls, NULL, NULL);
        if (c == BAD_SOCK) continue;
#ifdef SO_NOSIGPIPE
        int one = 1;
        setsockopt(c, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof one);
#endif
        char buf[8192], *method, *rpath, *body;
        buf[0] = 0;
        bool whole = read_request(c, buf, sizeof buf, &method, &rpath, &body);
        if (!whole && odd++ < 5)  // (what a phone that can't open the page does, for the log: a browser trying https?)
            LOG("[retroachievements] phone login: a connection that sent no web request (%s)\n",
                (unsigned char)buf[0] == 0x16 ? "a secure https one: the page is plain http"
                : !buf[0]                       ? "nothing sent"
                                                : "not one it could read");
        if (whole) {
            if (strcmp(rpath, path)) {  // (another address: the old code's, a browser's favicon, anyone else on the network)
                if (!strays++) LOG("[retroachievements] phone login: a request for another address, not answered "
                                   "(more aren't logged)\n");
                reply(c, 404, "text/plain; charset=utf-8", "Not found\n");
            } else if (!strcmp(method, "GET")) {
                if (!opened++) LOG("[retroachievements] phone login: a phone opened the page\n");
                reply(c, 200, "text/html; charset=utf-8", k_page);
            } else if (!strcmp(method, "POST")) {
                char tab_msg[300];
                bool in = phone_login(c, body, pad, tab_msg, sizeof tab_msg);
                memset(pad, 0, sizeof pad);
                fresh = true;  // (one try per code)
                if (in) {
                    pthread_mutex_lock(&p_lock);
                    p_st.done++;
                    pthread_mutex_unlock(&p_lock);
                    why = "logged in";
                }
                set_phone(in ? RA_PHONE_DONE : RA_PHONE_WAITING, tab_msg);
            } else {
                reply(c, 405, "text/plain; charset=utf-8", "Not here\n");
            }
        }
        memset(buf, 0, sizeof buf);
        sock_close(c);
    }
    if (ls != BAD_SOCK) sock_close(ls);
    memset(pad, 0, sizeof pad), memset(secret, 0, sizeof secret);
#ifdef _WIN32
    WSACleanup();
#endif
    LOG("[retroachievements] phone login: %s%s\n", fail ? "not started: " : "stopped: ", why ? why : "?");
    pthread_mutex_lock(&p_lock);
    if (fail) p_st.state = RA_PHONE_FAILED, snprintf(p_st.msg, sizeof p_st.msg, "%s", fail);
    else if (!strcmp(why, "the code ran out"))
        p_st.state = RA_PHONE_FAILED, snprintf(p_st.msg, sizeof p_st.msg, "The code ran out: press again for a new one.");
    else if (p_st.state != RA_PHONE_DONE) p_st.state = RA_PHONE_OFF, p_st.msg[0] = 0;
    p_st.size = 0, p_st.secs_left = 0;
    memset(p_st.qr, 0, sizeof p_st.qr);
    p_running = false;
    pthread_mutex_unlock(&p_lock);
    return NULL;
}

// ------------------------------------------------------------------ for the tab
void ra_phone_start(void) {
    pthread_mutex_lock(&p_lock);
    if (p_running) {  // (already up: the next address, if there's another)
        p_next = p_st.state == RA_PHONE_WAITING;
        pthread_mutex_unlock(&p_lock);
        return;
    }
    unsigned done = p_st.done;
    memset(&p_st, 0, sizeof p_st);
    p_st.done = done;
    p_st.state = RA_PHONE_WAITING;
    p_running = true, p_stop = p_next = false;
    p_seen = plat_now_ns();
    pthread_mutex_unlock(&p_lock);
    pthread_t t;
    if (pthread_create(&t, NULL, phone_thread, NULL) == 0) {
        pthread_detach(t);
    } else {
        pthread_mutex_lock(&p_lock);
        p_running = false;
        p_st.state = RA_PHONE_FAILED;
        snprintf(p_st.msg, sizeof p_st.msg, "The login page couldn't be opened on this computer.");
        pthread_mutex_unlock(&p_lock);
    }
}

void ra_phone_stop(void) {
    pthread_mutex_lock(&p_lock);
    p_stop = p_running;
    pthread_mutex_unlock(&p_lock);
}

void ra_phone_status(RaPhone *out) {
    pthread_mutex_lock(&p_lock);
    p_seen = plat_now_ns();
    *out = p_st;
    pthread_mutex_unlock(&p_lock);
}

bool ra_phone_dark(const RaPhone *p, int x, int y) { return p->size && qrcodegen_getModule(p->qr, x, y); }

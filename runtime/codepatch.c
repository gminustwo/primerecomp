// Code patches from mods (runtime/codepatch.h): the C side of tools/nso.py's apply_patches - the same formats and rules.
#include "codepatch.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>  // (strcasecmp)

typedef struct {
    uint8_t *img;
    size_t size;
    int done, skipped;
    size_t bytes;
} Target;

// one change: n bytes (or n times fill, fill >= 0) at offset off of the NSO as Atmosphere counts (header 0x100)
static void put(Target *t, uint64_t off, const uint8_t *b, size_t n, int fill) {
    if (off < 0x100 || off - 0x100 + n > t->size) { t->skipped++; return; }
    uint8_t *d = t->img + (off - 0x100);
    if (fill >= 0) memset(d, fill, n);
    else memcpy(d, b, n);
    t->done++, t->bytes += n;
}

// IPS ("PATCH" .. "EOF", 3-byte offsets) or IPS32 ("IPS32" .. "EEOF", 4-byte); size 0: a run (2-byte count, 1 byte)
static bool ips(const uint8_t *d, size_t n, Target *t) {
    int w;
    const char *end;
    if (n >= 5 && !memcmp(d, "PATCH", 5)) w = 3, end = "EOF";
    else if (n >= 5 && !memcmp(d, "IPS32", 5)) w = 4, end = "EEOF";
    else return false;
    for (size_t p = 5;;) {
        if (p + (size_t)w <= n && !memcmp(d + p, end, (size_t)w)) return true;
        if (p + (size_t)w + 2 > n) return false;
        uint64_t off = 0;
        for (int i = 0; i < w; i++) off = off << 8 | d[p + (size_t)i];
        size_t sz = (size_t)d[p + (size_t)w] << 8 | d[p + (size_t)w + 1];
        p += (size_t)w + 2;
        if (sz) {
            if (p + sz > n) return false;
            if (t) put(t, off, d + p, sz, -1);
            p += sz;
        } else {
            if (p + 3 > n) return false;
            if (t) put(t, off, NULL, (size_t)d[p] << 8 | d[p + 1], d[p + 2]);
            p += 3;
        }
    }
}

static int hexval(int c) { return isdigit(c) ? c - '0' : isxdigit(c) ? (tolower(c) - 'a' + 10) : -1; }

// IPSwitch .pchtxt: @nsobid-<id>, @flag offset_shift <n>, @enabled / @disabled (used until one says otherwise),
// @little-endian / @big-endian, @stop; "<hex offset> <hex value | "string">"; # and // start comments. bid: its
// @nsobid; t NULL: only that.
static bool pchtxt(char *text, char *bid, size_t bid_n, Target *t) {
    long long shift = 0;
    bool on = true, little = false;
    bid[0] = 0;
    for (char *line = strtok(text, "\r\n"); line; line = strtok(NULL, "\r\n")) {
        if (!strchr(line, '"')) {  // (a "string" may hold #)
            char *c = strstr(line, "//");
            if (c) *c = 0;
            if ((c = strchr(line, '#'))) *c = 0;
        }
        while (isspace((unsigned char)*line)) line++;
        size_t l = strlen(line);
        while (l && isspace((unsigned char)line[l - 1])) line[--l] = 0;
        if (!l) continue;
        if (!strncasecmp(line, "@nsobid-", 8)) {
            snprintf(bid, bid_n, "%s", line + 8);
        } else if (!strncasecmp(line, "@flag offset_shift", 18)) {
            const char *v = strrchr(line, ' ');
            shift = strtoll(v ? v + 1 : "0", NULL, 0);
        } else if (!strncasecmp(line, "@enabled", 8)) {
            on = true;
        } else if (!strncasecmp(line, "@disabled", 9)) {
            on = false;
        } else if (!strncasecmp(line, "@little-endian", 14)) {
            little = true;
        } else if (!strncasecmp(line, "@big-endian", 11)) {
            little = false;
        } else if (!strncasecmp(line, "@stop", 5)) {
            break;
        } else if (line[0] != '@' && on && t) {
            char *v = line;
            while (*v && !isspace((unsigned char)*v)) v++;
            if (!*v) continue;
            *v++ = 0;
            while (isspace((unsigned char)*v)) v++;
            uint64_t off = strtoull(line, NULL, 16) + (uint64_t)shift;
            uint8_t b[4096];
            size_t n = 0;
            if (*v == '"') {
                char *e = strrchr(v + 1, '"');
                if (!e) continue;
                for (char *s = v + 1; s < e && n < sizeof b; s++) {
                    if (*s != '\\' || s + 1 >= e) { b[n++] = (uint8_t)*s; continue; }
                    s++;
                    if (*s == 'n') b[n++] = '\n';
                    else if (*s == 't') b[n++] = '\t';
                    else if (*s == 'r') b[n++] = '\r';
                    else if (*s == '0') b[n++] = 0;
                    else if (*s == 'x' && s + 2 < e && hexval(s[1]) >= 0 && hexval(s[2]) >= 0)
                        b[n++] = (uint8_t)(hexval(s[1]) << 4 | hexval(s[2])), s += 2;
                    else b[n++] = (uint8_t)*s;
                }
            } else {
                for (char *s = v; hexval(s[0]) >= 0 && hexval(s[1]) >= 0 && n < sizeof b; s += 2)
                    b[n++] = (uint8_t)(hexval(s[0]) << 4 | hexval(s[1]));
                if (little)
                    for (size_t i = 0; i < n / 2; i++) { uint8_t x = b[i]; b[i] = b[n - 1 - i]; b[n - 1 - i] = x; }
            }
            if (n) put(t, off, b, n, -1);
        }
    }
    return bid[0] != 0;
}

// the patch's build id (hex; trailing zeros may be left out) against the NSO's 32 bytes
static bool same_build(const char *hex, const uint8_t id[32]) {
    char want[65], got[65];
    size_t l = strlen(hex);
    if (!l || l > 64) return false;
    for (size_t i = 0; i < 64; i++) {
        int c = i < l ? tolower((unsigned char)hex[i]) : '0';
        if (hexval(c) < 0) return false;
        want[i] = (char)c;
    }
    for (int i = 0; i < 32; i++) snprintf(got + i * 2, 3, "%02x", id[i]);
    want[64] = got[64] = 0;
    return !strcmp(want, got);
}

bool codepatch_apply(const char *path, const uint8_t build_id[32], uint8_t *image, size_t size, int *changes,
                     size_t *bytes, char *msg, size_t msg_size) {
    *changes = 0, *bytes = 0, msg[0] = 0;
    FILE *f = fopen(path, "rb");
    if (!f) { snprintf(msg, msg_size, "not readable"); return false; }
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *d = len > 0 && len < (64l << 20) ? malloc((size_t)len + 1) : NULL;
    bool read = d && fread(d, 1, (size_t)len, f) == (size_t)len;
    fclose(f);
    if (!read) { free(d); snprintf(msg, msg_size, "not readable"); return false; }
    d[len] = 0;
    const char *name = strrchr(path, '/'), *bs = strrchr(path, '\\');
    name = bs > name ? bs + 1 : name ? name + 1 : path;
    size_t nl = strlen(name);
    bool txt = nl > 7 && !strcasecmp(name + nl - 7, ".pchtxt");
    char bid[160];
    Target t = {image, size, 0, 0, 0};
    bool ok;
    if (txt) {
        char *copy = malloc((size_t)len + 1);  // (strtok writes into it: one pass for the build id, one to apply)
        memcpy(copy, d, (size_t)len + 1);
        ok = pchtxt(copy, bid, sizeof bid, NULL);
        free(copy);
        if (ok && same_build(bid, build_id)) pchtxt((char *)d, bid, sizeof bid, &t);
    } else {
        snprintf(bid, sizeof bid, "%.*s", (int)(strrchr(name, '.') ? strrchr(name, '.') - name : (long)nl), name);
        ok = ips(d, (size_t)len, NULL);
        if (ok && same_build(bid, build_id)) ips(d, (size_t)len, &t);
    }
    free(d);
    if (!ok) { snprintf(msg, msg_size, txt ? "no @nsobid line" : "not an IPS file"); return false; }
    if (!same_build(bid, build_id)) { snprintf(msg, msg_size, "made for build %.16s..., not this one", bid); return false; }
    *changes = t.done, *bytes = t.bytes;
    if (t.skipped) snprintf(msg, msg_size, "%d outside the image (left out)", t.skipped);
    return true;
}

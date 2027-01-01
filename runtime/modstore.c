// The mods page's mods: control schemes, ways to play and looks that the program can do but that aren't among its
// settings, and replacement textures. Each is a download from the project's mods site (github.com/gminustwo/mods), a
// folder in mods/ with a mod.ini, which says what it is and which of the program's FEATURES it switches on, and / or
// with textures. A mod has no code: what comes from the site can't do anything the program doesn't already know.
//
//   mods/<id>/mod.ini   [mod]  id, name, author, version, kind, about, feature, not_with, text (once per paragraph)
//   mods/<id>/textures/ tex_<size>_<name>.png / .dds, in any folders (nvn/vulkan/texmods.c: what such a file is)
//
// A mod with textures and no feature is on unless the settings have it in store_mods_off. Textures change as the game
// starts (store_pending: until then others are in use than those chosen).
//
// The project's own mods also come with the program (tools/mods, modstore_own.h): they install without the site, and on
// Android (no curl there). Whether a mod is on is its feature's setting, in reprimed.ini as before they were mods;
// features that were on then get their mods by themselves, once (mods_format).
//
// The site is asked only when the Mods tab opens. Nothing is sent but the requests. What's downloaded has to have the size
// and the SHA-256 that the site's list has for it. Tests: LARECOMP_MODS_LIST=<address of a catalog.json>; a source
// checkout asks nothing without it.
#include "modstore.h"

#include <ctype.h>
#include <dirent.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>  // (rmdir)

#include "mods.h"
#include "modstore_own.h"  // (OWN_MODS: made by tools/mods/make_mods.py)
#include "nvn/inflate.h"
#include "paths.h"
#include "platform.h"
#include "rt.h"
#include "settings.h"

#define SITE "https://gminustwo.github.io/mods/reprimed/"
#define STORE_MAX 128
#define MOST_LIST (4 << 20)
#define MOST_MOD (95 << 20)    // bytes: the site's own most
#define MOST_INSIDE (1ull << 30)  // ... unpacked
#define MOST_PICTURE "1048576"
#define MODS_FORMAT 2

// (since: the mods_format that made a mod of it - settings from before that get the mod if they have it on)
static const struct { const char *name; bool *on; int since; } FEATURES[] = {
    {"flick_stick", &g_settings.flick_stick, 1},         {"legacy_sticks", &g_settings.legacy_sticks, 1},
    {"swap_map_sticks", &g_settings.swap_map_sticks, 1}, {"scan_dash", &g_settings.scan_dash, 1},
    {"charge_at_once", &g_settings.charge_at_once, 1},   {"original_doors", &g_settings.original_doors, 1},
    {"instant_scan", &g_settings.instant_scan, 2},
};
#define N_FEATURES ((int)(sizeof FEATURES / sizeof *FEATURES))

typedef struct {
    StoreMod m;
    const char *own;            // the program's own mod.ini of it (NULL: none)
    bool listed;                // the site has it:
    char version[13], url[300], sha[65], thumb[300];
    char look[13];              // which picture thumb is now: its version, or the start of its SHA-256 if the list has it
} Entry;

static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static Entry g_e[STORE_MAX];
static int g_n;
static bool g_looking, g_listed, g_getting;
static char g_problem[200];
static char g_want[STORE_MAX][41];  // those to get, the first one on its way
static int g_nwant;

const char *store_page(void) { return SITE; }

static bool *feature(const char *name) {
    for (int i = 0; i < N_FEATURES; i++)
        if (!strcmp(FEATURES[i].name, name)) return FEATURES[i].on;
    return NULL;
}

// The ids in a '|' list of the settings
static const char *in_list(const char *list, const char *id) {
    size_t n = strlen(id);
    for (const char *p = list; p && *p; p = strchr(p, '|'), p = p ? p + 1 : NULL)
        if (!strncmp(p, id, n) && (!p[n] || p[n] == '|')) return p;
    return NULL;
}
static void put_in_list(char *list, size_t cap, const char *id, bool in) {
    char *at = (char *)in_list(list, id);
    size_t n = strlen(id), l = strlen(list);
    if (!in && at) {
        char *next = at + n + (at[n] == '|');
        memmove(at, next, strlen(next) + 1);
        l = strlen(list);
        if (l && list[l - 1] == '|') list[l - 1] = 0;
    } else if (in && !at && l + n + 2 <= cap) snprintf(list + l, cap - l, "%s%s", l ? "|" : "", id);
}

// A mod's switch: its feature's setting, or - one that is textures alone - not being in the list of those that are off
static bool is_on(const StoreMod *m) {
    const bool *f = feature(m->feature);
    return f ? *f : m->textures && !in_list(g_settings.store_mods_off, m->id);
}
static void put_on(const StoreMod *m, bool on) {
    bool *f = feature(m->feature);
    if (f) *f = on;
    else if (m->textures) put_in_list(g_settings.store_mods_off, sizeof g_settings.store_mods_off, m->id, !on);
}

static bool is_id(const char *s) {
    size_t n = strlen(s);
    if (!n || n > 40 || s[0] == '-') return false;
    for (; *s; s++)
        if (!((*s >= 'a' && *s <= 'z') || (*s >= '0' && *s <= '9') || *s == '-')) return false;
    return true;
}

// ------------------------------------------------------------------ SHA-256 (FIPS 180-4)
static uint32_t ror(uint32_t x, int n) { return x >> n | x << (32 - n); }
static void sha256_block(uint32_t h[8], const uint8_t *p) {
    static const uint32_t K[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01,
        0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
        0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
        0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08,
        0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
        0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
    uint32_t w[64], v[8];
    for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[i * 4] << 24 | p[i * 4 + 1] << 16 | p[i * 4 + 2] << 8 | p[i * 4 + 3];
    for (int i = 16; i < 64; i++)
        w[i] = w[i - 16] + w[i - 7] + (ror(w[i - 15], 7) ^ ror(w[i - 15], 18) ^ w[i - 15] >> 3) +
               (ror(w[i - 2], 17) ^ ror(w[i - 2], 19) ^ w[i - 2] >> 10);
    memcpy(v, h, sizeof v);
    for (int i = 0; i < 64; i++) {
        uint32_t a = v[7] + (ror(v[4], 6) ^ ror(v[4], 11) ^ ror(v[4], 25)) + ((v[4] & v[5]) ^ (~v[4] & v[6])) + K[i] + w[i];
        uint32_t b = (ror(v[0], 2) ^ ror(v[0], 13) ^ ror(v[0], 22)) + ((v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]));
        memmove(v + 1, v, 7 * sizeof *v);
        v[4] += a, v[0] = a + b;
    }
    for (int i = 0; i < 8; i++) h[i] += v[i];
}
static void sha256_hex(const uint8_t *d, size_t n, char out[65]) {
    uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    size_t k = 0;
    for (; k + 64 <= n; k += 64) sha256_block(h, d + k);
    uint8_t end[128] = {0};
    size_t left = n - k, l = left < 56 ? 64 : 128;
    memcpy(end, d + k, left);
    end[left] = 0x80;
    for (int i = 0; i < 8; i++) end[l - 1 - i] = (uint8_t)((uint64_t)n * 8 >> (8 * i));
    for (size_t i = 0; i < l; i += 64) sha256_block(h, end + i);
    for (int i = 0; i < 8; i++) snprintf(out + i * 8, 9, "%08x", h[i]);
}

// ------------------------------------------------------------------ mod.ini
// False: not one, or for a feature this version of the program doesn't have
static bool read_ini(const char *s, StoreMod *m) {
    memset(m, 0, sizeof *m);
    if (!strncmp(s, "\xEF\xBB\xBF", 3)) s += 3;
    if (strncmp(s, "[mod]", 5)) return false;
    const struct { const char *key; char *to; size_t n; } at[] = {
        {"id", m->id, sizeof m->id},          {"name", m->name, sizeof m->name},          {"author", m->author, sizeof m->author},
        {"kind", m->kind, sizeof m->kind},    {"version", m->version, sizeof m->version}, {"about", m->about, sizeof m->about},
        {"feature", m->feature, sizeof m->feature}, {"not_with", m->not_with, sizeof m->not_with}};
    while (*s) {
        const char *e = s + strcspn(s, "\r\n"), *q = memchr(s, '=', (size_t)(e - s));
        if (q && *s != ';' && *s != '#') {
            const char *k1 = q, *v = q + 1, *v1 = e;
            while (k1 > s && isspace((unsigned char)k1[-1])) k1--;
            while (v < v1 && isspace((unsigned char)*v)) v++;
            while (v1 > v && isspace((unsigned char)v1[-1])) v1--;
            size_t kl = (size_t)(k1 - s);
            for (size_t i = 0; i < sizeof at / sizeof *at; i++)
                if (kl == strlen(at[i].key) && !strncmp(s, at[i].key, kl)) snprintf(at[i].to, at[i].n, "%.*s", (int)(v1 - v), v);
            if (kl == 4 && !strncmp(s, "text", 4)) {
                size_t l = strlen(m->text);
                snprintf(m->text + l, sizeof m->text - l, "%s%.*s", l ? "\n\n" : "", (int)(v1 - v), v);
            }
        }
        s = e + strspn(e, "\r\n");
    }
    return is_id(m->id) && m->name[0] && (!m->feature[0] || feature(m->feature));
}

static char *read_all(const char *path, size_t most, size_t *len) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *d = n >= 0 && (size_t)n <= most ? malloc((size_t)n + 1) : NULL;
    if (d && fread(d, 1, (size_t)n, f) != (size_t)n) free(d), d = NULL;
    fclose(f);
    if (d) d[n] = 0, *len = (size_t)n;
    return d;
}

static void remove_tree(const char *dir) {  // (a path in the data folder; whole for Windows, which wants that off the main thread)
    char p[1400];
    snprintf(p, sizeof p, "%s/%s", rt_data_root(), dir);
    plat_remove_tree(p);
}

bool texmods_name(const char *file, uint64_t *key);  // runtime/nvn/vulkan/texmods.c
static bool textures_in(const char *dir, int depth) {
    DIR *d = opendir(dir);
    bool found = false;
    for (struct dirent *e; d && !found && (e = readdir(d));) {
        char p[1100];
        struct stat st;
        if (e->d_name[0] == '.') continue;
        snprintf(p, sizeof p, "%s/%s", dir, e->d_name);
        if (stat(p, &st)) continue;
        found = S_ISDIR(st.st_mode) ? depth < 8 && textures_in(p, depth + 1) : texmods_name(e->d_name, NULL);
    }
    if (d) closedir(d);
    return found;
}

// mods/<folder> as it is there. False: none of these mods, or nothing this version of the program can use
static bool read_mod(const char *folder, StoreMod *m) {
    char p[300];
    size_t n;
    if (!is_id(folder)) return false;
    snprintf(p, sizeof p, "%s/%s/mod.ini", mods_folder(), folder);
    char *s = read_all(p, 1 << 16, &n);
    bool ok = s && read_ini(s, m) && !strcmp(m->id, folder);
    free(s);
    if (!ok) return false;
    snprintf(p, sizeof p, "%s/%s", mods_folder(), folder);
    m->textures = textures_in(p, 1);
    return m->feature[0] || m->textures;
}

int store_textures(const char *folder) {
    StoreMod m;
    return read_mod(folder, &m) ? is_on(&m) : -1;
}

static bool write_ini(const char *id, const char *text, size_t n) {
    char p[300], t[320];
    mkdir(mods_folder(), 0755);
    snprintf(p, sizeof p, "%s/%s", mods_folder(), id);
    mkdir(p, 0755);
    snprintf(p, sizeof p, "%s/%s/mod.ini", mods_folder(), id);
    snprintf(t, sizeof t, "%s.new", p);
    FILE *f = fopen(t, "wb");
    bool ok = f && fwrite(text, 1, n, f) == n;
    if (f) ok = fclose(f) == 0 && ok;
    if (ok) remove(p), ok = rename(t, p) == 0;
    if (!ok) remove(t), LOG("[mods] %s can't be written\n", p);
    return ok;
}

// ------------------------------------------------------------------ the list
static Entry *find(const char *id) {  // (g_lock held)
    for (int i = 0; i < g_n; i++)
        if (!strcmp(g_e[i].m.id, id)) return &g_e[i];
    return NULL;
}
static Entry *add(const char *id) {  // (the same)
    Entry *e = find(id);
    if (e || g_n == STORE_MAX) return e;
    e = &g_e[g_n++];
    memset(e, 0, sizeof *e);
    snprintf(e->m.id, sizeof e->m.id, "%s", id);
    return e;
}

static void picture_of(Entry *e) {  // (its file from the site, if it's in the cache)
    char p[200];
    struct stat st;
    snprintf(p, sizeof p, "cache/mods/%s-%s.png", e->m.id, e->look);
    if (!e->listed || stat(p, &st)) return;
    snprintf(e->m.picture, sizeof e->m.picture, "%s", p);
    e->m.stamp = (long long)st.st_mtime;
}

// What a mod.ini says into its entry, which keeps what it is here and now
static void take(Entry *e, const StoreMod *m) {
    StoreMod was = e->m;
    e->m = *m;
    memcpy(e->m.picture, was.picture, sizeof was.picture);
    e->m.stamp = was.stamp, e->m.size = was.size, e->m.here = was.here, e->m.busy = was.busy;
}

static void mark_newer(Entry *e) {
    int a[3] = {0}, b[3] = {0};
    sscanf(e->m.version, "%d.%d.%d", &a[0], &a[1], &a[2]);
    sscanf(e->version, "%d.%d.%d", &b[0], &b[1], &b[2]);
    e->m.newer = e->m.here && e->listed && (b[0] != a[0] ? b[0] > a[0] : b[1] != a[1] ? b[1] > a[1] : b[2] > a[2]);
}

void store_scan(void) {
    settings_load();
    pthread_mutex_lock(&g_lock);
    static bool first = true;
    StoreMod m;
    for (size_t i = 0; first && i < sizeof OWN_MODS / sizeof *OWN_MODS; i++)
        if (read_ini(OWN_MODS[i], &m)) {
            Entry *e = add(m.id);
            if (e) e->own = OWN_MODS[i], take(e, &m);
        }
    for (int i = 0; i < g_n; i++) g_e[i].m.here = false;
    DIR *d = opendir(mods_folder());
    for (struct dirent *f; d && (f = readdir(d));) {
        char p[300];
        struct stat st;
        if (!is_id(f->d_name)) continue;
        snprintf(p, sizeof p, "%s/%s/mod.ini", mods_folder(), f->d_name);
        if (stat(p, &st)) continue;
        Entry *e = read_mod(f->d_name, &m) ? add(m.id) : NULL;
        if (e) take(e, &m), e->m.here = true, mark_newer(e);
        else if (first) LOG("[mods] %s isn't a mod this version can use\n", p);
    }
    if (d) closedir(d);
    // (on from before they were mods: they get theirs; on without its mod since: it was taken out of the folder)
    bool save = false;
    for (int k = 0; k < N_FEATURES; k++) {
        if (!*FEATURES[k].on) continue;
        Entry *own = NULL;
        bool here = false;
        for (int i = 0; i < g_n; i++)
            if (!strcmp(g_e[i].m.feature, FEATURES[k].name)) {
                here |= g_e[i].m.here;
                if (g_e[i].own) own = &g_e[i];
            }
        if (here) continue;
        if (g_settings.mods_format < FEATURES[k].since && own && write_ini(own->m.id, own->own, strlen(own->own))) {
            own->m.here = true;
            LOG("[mods] %s was switched on in the settings: it's a mod now, installed\n", own->m.name);
        } else *FEATURES[k].on = false, save = true;
    }
    if (g_settings.mods_format < MODS_FORMAT) g_settings.mods_format = MODS_FORMAT, save = true;
    for (int i = 0; first && i < g_n; i++)
        if (g_e[i].m.here)
            LOG("[mods] %s %s: %s\n", g_e[i].m.name, g_e[i].m.version, is_on(&g_e[i].m) ? "on" : "off");
    first = false;
    pthread_mutex_unlock(&g_lock);
    if (save) settings_save();
}

int store_count(void) {
    pthread_mutex_lock(&g_lock);
    int n = g_n;
    pthread_mutex_unlock(&g_lock);
    return n;
}

bool store_info(int i, StoreMod *out) {
    pthread_mutex_lock(&g_lock);
    bool ok = i >= 0 && i < g_n;
    if (ok) {
        *out = g_e[i].m;
        out->on = out->here && is_on(out);
        char p[1200];
        struct stat st;
        snprintf(p, sizeof p, "%s/cache/mods/%s.zip", rt_data_root(), out->id);
        out->got = out->busy && out->size && !stat(p, &st) ? (float)((double)st.st_size / (double)out->size) : 0;
    }
    pthread_mutex_unlock(&g_lock);
    return ok;
}

// The textures of the mods that are on, as one number (in any order)
static uint64_t textures_on(void) {  // (g_lock held)
    uint64_t all = g_settings.texture_mods;
    for (int i = 0; i < g_n; i++) {
        const StoreMod *m = &g_e[i].m;
        if (!m->here || !m->textures || !is_on(m)) continue;
        uint64_t h = 0xcbf29ce484222325ull;
        for (const char *c = m->id; *c; c++) h = (h ^ (uint8_t)*c) * 0x100000001b3ull;
        for (const char *c = m->version; *c; c++) h = (h ^ (uint8_t)*c) * 0x100000001b3ull;
        all += h;
    }
    return all;
}
static uint64_t g_used;  // ... as the game started
static bool g_started;
void store_started(void) {
    pthread_mutex_lock(&g_lock);
    g_used = textures_on(), g_started = true;
    pthread_mutex_unlock(&g_lock);
}
bool store_pending(void) {
    pthread_mutex_lock(&g_lock);
    bool other = g_started && textures_on() != g_used;
    pthread_mutex_unlock(&g_lock);
    return other;
}

bool store_looking(void) {
    pthread_mutex_lock(&g_lock);
    bool l = g_looking;
    pthread_mutex_unlock(&g_lock);
    return l;
}

void store_problem(char *out, size_t n) {
    pthread_mutex_lock(&g_lock);
    snprintf(out, n, "%s", g_problem);
    pthread_mutex_unlock(&g_lock);
}

static void problem(const char *t) {
    pthread_mutex_lock(&g_lock);
    snprintf(g_problem, sizeof g_problem, "%s", t);
    pthread_mutex_unlock(&g_lock);
    if (*t) LOG("[mods] %s\n", t);
}

// ------------------------------------------------------------------ the site
bool find_curl(char *out, size_t n);                                            // runtime/update.c
const char *json_str(const char *at, const char *key, char *out, size_t n);     // (the same)

static const char *list_url(void) {
    const char *t = getenv("LARECOMP_MODS_LIST");
    return t ? t : SITE "catalog.json";
}
// (a source checkout: no network in tests. Not rt_dev_mode: a Windows player's folder is that too)
static bool may_ask(void) { return getenv("LARECOMP_MODS_LIST") || !rt_from_source(); }

static bool fetch(const char *url, const char *path, const char *most) {
    char curl[512], log[1100];
    if (!find_curl(curl, sizeof curl)) return false;
    snprintf(log, sizeof log, "%s/cache/mods.log", rt_data_root());
    remove(path);
    // (a large mod may take long: given up when nothing comes any more)
    const char *argv[] = {curl, "-fsSL", "--max-time", "3600", "--speed-limit", "1", "--speed-time", "30", "--connect-timeout", "10",
                          "--max-filesize", most,
                          "-A", "Reprimed-mods", "-o", path, url, NULL};
    PlatProc p = plat_spawn(argv, log, false);
    int r = p ? plat_proc_wait(p, true) : -1;
    if (r) remove(path), LOG("[mods] %s: curl %d\n", url, r);
    return r == 0;
}

// An address in the list: from the list's own place, or whole ("": none that is asked)
static void address(const char *to, char *out, size_t n) {
    const char *list = list_url(), *slash = strrchr(list, '/');
    *out = 0;
    if (!*to || strstr(to, "..")) return;
    if (!strncmp(to, "https://", 8)) snprintf(out, n, "%s", to);
    else if (!strstr(to, "://") && slash) snprintf(out, n, "%.*s%s", (int)(slash + 1 - list), list, to);
}

static void *look_thread(void *arg) {
    (void)arg;
    char path[1100];
    snprintf(path, sizeof path, "%s/cache", rt_data_root());
    mkdir(path, 0755);
    snprintf(path, sizeof path, "%s/cache/mods", rt_data_root());
    mkdir(path, 0755);
    snprintf(path, sizeof path, "%s/cache/mods/catalog.json", rt_data_root());
    size_t len = 0;
    char *j = fetch(list_url(), path, "4194304") ? read_all(path, MOST_LIST, &len) : NULL;
    int n = 0;
    const char *at = j ? strstr(j, "\"mods\"") : NULL;
    while (at && (at = strchr(at, '{'))) {
        const char *end = strchr(at, '}');  // (flat: no object in one)
        if (!end) break;
        char *o = malloc((size_t)(end - at) + 1), to[300];
        memcpy(o, at, (size_t)(end - at)), o[end - at] = 0;
        at = end;
        Entry e = {0};
        json_str(o, "id", e.m.id, sizeof e.m.id);
        json_str(o, "name", e.m.name, sizeof e.m.name);
        json_str(o, "author", e.m.author, sizeof e.m.author);
        json_str(o, "kind", e.m.kind, sizeof e.m.kind);
        json_str(o, "version", e.version, sizeof e.version);
        json_str(o, "about", e.m.about, sizeof e.m.about);
        json_str(o, "sha256", e.sha, sizeof e.sha);
        if (json_str(o, "url", to, sizeof to)) address(to, e.url, sizeof e.url);
        if (json_str(o, "thumb", to, sizeof to)) address(to, e.thumb, sizeof e.thumb);
        char look[65] = "";
        json_str(o, "thumb_sha256", look, sizeof look);
        snprintf(e.look, sizeof e.look, "%.12s", strlen(look) == 64 && strspn(look, "0123456789abcdef") == 64 ? look : e.version);
        const char *size = strstr(o, "\"size\":");
        if (size) e.m.size = strtoull(size + 7, NULL, 10);
        bool good = is_id(e.m.id) && e.m.name[0] && e.url[0] && strlen(e.sha) == 64 && e.m.size && e.m.size <= MOST_MOD;
        for (const char *c = e.version; *c; c++) good &= isalnum((unsigned char)*c) || *c == '.';  // (part of a file's name)
        free(o);
        if (!good) continue;
        pthread_mutex_lock(&g_lock);
        bool known = find(e.m.id) != NULL;
        Entry *t = add(e.m.id);
        if (t) {
            if (!known) {
                t->m = e.m;
                snprintf(t->m.version, sizeof t->m.version, "%s", e.version);
            }
            t->listed = true, t->m.size = e.m.size;
            memcpy(t->version, e.version, sizeof t->version), memcpy(t->url, e.url, sizeof t->url);
            memcpy(t->sha, e.sha, sizeof t->sha), memcpy(t->thumb, e.thumb, sizeof t->thumb);
            memcpy(t->look, e.look, sizeof t->look);
            mark_newer(t);
            picture_of(t);
            n++;
        }
        pthread_mutex_unlock(&g_lock);
    }
    free(j);
    pthread_mutex_lock(&g_lock);
    g_looking = false, g_listed = n > 0;
    pthread_mutex_unlock(&g_lock);
    if (n) LOG("[mods] %d mods on the site\n", n);
    problem(n ? "" : "The mods site can't be reached. These come with the program.");
    for (int i = 0; n && i < store_count(); i++) {  // the pictures that aren't here yet
        pthread_mutex_lock(&g_lock);
        Entry e = g_e[i];
        pthread_mutex_unlock(&g_lock);
        if (!e.listed || e.m.picture[0] || !e.thumb[0]) continue;
        char file[1200], part[1210];
        snprintf(file, sizeof file, "%s/cache/mods/%s-%s.png", rt_data_root(), e.m.id, e.look);
        snprintf(part, sizeof part, "%s.part", file);
        if (!fetch(e.thumb, part, MOST_PICTURE)) continue;
        remove(file);
        rename(part, file);
        pthread_mutex_lock(&g_lock);
        picture_of(&g_e[i]);
        pthread_mutex_unlock(&g_lock);
    }
    return NULL;
}

void store_look(void) {
    char curl[512];
    if (!may_ask() || !find_curl(curl, sizeof curl)) return;
    pthread_mutex_lock(&g_lock);
    bool go = !g_looking && !g_listed;
    if (go) g_looking = true;
    pthread_mutex_unlock(&g_lock);
    pthread_t t;
    if (!go) return;
    if (pthread_create(&t, NULL, look_thread, NULL) == 0) pthread_detach(t);
    else look_thread(NULL);
}

// ------------------------------------------------------------------ installing
static uint32_t le(const uint8_t *p, int n) {
    uint32_t v = 0;
    for (int i = n - 1; i >= 0; i--) v = v << 8 | p[i];
    return v;
}
// One file of a .zip
typedef struct {
    char name[260];
    uint32_t how, packed, size;
    size_t data;
} ZipFile;
// The files of z: f(ud) for each until one says false. False: it isn't a .zip, or it's damaged
static bool zip_each(const uint8_t *z, size_t n, bool (*f)(const uint8_t *z, const ZipFile *file, void *ud), void *ud) {
    size_t e = n < 22 ? 0 : n - 22;
    if (n < 22) return false;
    while (e && le(z + e, 4) != 0x06054b50) e--;
    if (le(z + e, 4) != 0x06054b50) return false;
    uint32_t count = le(z + e + 10, 2);
    size_t at = le(z + e + 16, 4);
    for (uint32_t i = 0; i < count; i++) {
        if (at + 46 > n || le(z + at, 4) != 0x02014b50) return false;
        ZipFile file = {.how = le(z + at + 10, 2), .packed = le(z + at + 20, 4), .size = le(z + at + 24, 4)};
        uint32_t nl = le(z + at + 28, 2);
        size_t local = le(z + at + 42, 4), next = at + 46 + nl + le(z + at + 30, 2) + le(z + at + 32, 2);
        if (at + 46 + nl > n || local + 30 > n || le(z + local, 4) != 0x04034b50) return false;
        file.data = local + 30 + le(z + local + 26, 2) + le(z + local + 28, 2);
        if (file.data + file.packed > n) return false;
        if (nl < sizeof file.name) {  // (a longer one is none of a mod's)
            snprintf(file.name, sizeof file.name, "%.*s", (int)nl, (const char *)z + at + 46);
            if (!f(z, &file, ud)) return true;
        }
        at = next;
    }
    return true;
}
static char *zip_data(const uint8_t *z, const ZipFile *f) {  // (malloc'd, a 0 after it; NULL: damaged)
    uint8_t *d = NULL;
    size_t got = 0;
    if (f->how == 0 && f->packed == f->size) d = malloc((size_t)f->size + 1), got = f->size;
    else if (f->how == 8) d = rt_inflate_raw(z + f->data, f->packed, &got);
    if (d && f->how == 0) memcpy(d, z + f->data, got);
    char *s = d && got == f->size ? realloc(d, got + 1) : NULL;
    if (!s) { free(d); return NULL; }
    s[got] = 0;
    return s;
}

// A path in a .zip that stays in the folder it's unpacked to, on every system
static bool safe_path(const char *p) {
    if (!*p || strlen(p) > 200) return false;
    for (const char *c = p; *c; c++)
        if ((unsigned char)*c < 0x20 || strchr("<>:\"|?*\\", *c)) return false;
    for (const char *s = p; *s;) {
        size_t l = strcspn(s, "/");
        if (!l || s[0] == '.' || s[0] == ' ' || s[l - 1] == '.' || s[l - 1] == ' ') return false;
        s += l;
        if (*s == '/' && !*++s) return false;  // (a folder)
    }
    return true;
}
static bool ends_in(const char *s, const char *end) {
    size_t a = strlen(s), b = strlen(end);
    return a > b && !strcasecmp(s + a - b, end);
}
// What of a mod's .zip is taken besides its mod.ini: textures, and words that come with them (who made them)
static bool is_words(const char *p) { return !strchr(p, '/') && (ends_in(p, ".txt") || ends_in(p, ".md")); }
static bool belongs(const char *p) {
    const char *slash = strrchr(p, '/');
    return safe_path(p) && (is_words(p) || (!strncmp(p, "textures/", 9) && texmods_name(slash + 1, NULL)));
}

typedef struct {
    char folder[260];   // the one in the .zip with the mod.ini ("": it has none), with its '/'
    char *ini;
    uint64_t inside;
    char to[300];       // the folder to unpack to
    bool bad;           // (a file of it is damaged, or can't be written)
} Unpack;
static bool find_ini(const uint8_t *z, const ZipFile *f, void *ud) {
    Unpack *u = ud;
    const char *slash = strrchr(f->name, '/'), *name = slash ? slash + 1 : f->name;
    if (strcmp(name, "mod.ini") || f->size > 1 << 16) return true;
    u->ini = zip_data(z, f);
    snprintf(u->folder, sizeof u->folder, "%.*s", (int)(name - f->name), f->name);
    return false;
}
static bool unpack_one(const uint8_t *z, const ZipFile *f, void *ud) {
    Unpack *u = ud;
    size_t l = strlen(u->folder);
    if (strncmp(f->name, u->folder, l) || !belongs(f->name + l)) return true;
    char p[600];
    size_t root = strlen(u->to) + 1;
    snprintf(p, sizeof p, "%s/%s", u->to, f->name + l);
    for (char *s = p + root; (s = strchr(s, '/')); s++) *s = 0, mkdir(p, 0755), *s = '/';
    u->inside += f->size;
    char *d = u->inside <= MOST_INSIDE ? zip_data(z, f) : NULL;
    FILE *o = d ? fopen(p, "wb") : NULL;
    u->bad = !o || fwrite(d, 1, f->size, o) != f->size;
    if (o && fclose(o)) u->bad = true;
    free(d);
    return !u->bad;
}

static void each_words(const char *dir, const char *to) {  // dir's .txt and .md files moved to `to` (NULL: deleted)
    DIR *d = opendir(dir);
    for (struct dirent *e; d && (e = readdir(d));) {
        char p[600], t[600];
        if (!is_words(e->d_name)) continue;
        snprintf(p, sizeof p, "%s/%s", dir, e->d_name);
        if (!to) { remove(p); continue; }
        snprintf(t, sizeof t, "%s/%s", to, e->d_name);
        remove(t);
        rename(p, t);
    }
    if (d) closedir(d);
}

// The .zip of the mod `id` into its folder, in place of an older version of it: unpacked beside it first (mods/.<id>),
// so that one that fails leaves what was there. NULL, *m what it is: done; else why not, for after the mod's name
static const char *install(const char *id, const uint8_t *z, size_t n, StoreMod *m) {
    Unpack u = {0};
    char at[300], tex[320], fresh[320], old[320];
    if (!zip_each(z, n, find_ini, &u) || !u.ini) return "has no mod in its download.";
    const char *why = NULL;
    if (!read_ini(u.ini, m) || strcmp(m->id, id)) why = "needs a newer version of this program.";
    snprintf(at, sizeof at, "%s/%s", mods_folder(), id);
    snprintf(u.to, sizeof u.to, "%s/.%s", mods_folder(), id);
    snprintf(old, sizeof old, "%s/.%s.old", mods_folder(), id);
    snprintf(tex, sizeof tex, "%s/textures", at);
    snprintf(fresh, sizeof fresh, "%s/textures", u.to);
    if (!why) {
        mkdir(mods_folder(), 0755);
        remove_tree(u.to);  // (left by one that was cut off)
        remove_tree(old);
        mkdir(u.to, 0755);
        if (!zip_each(z, n, unpack_one, &u) || u.bad) why = "could not be unpacked to the mods folder.";
        m->textures = !why && textures_in(u.to, 1);
        if (!why && !m->textures && !m->feature[0]) why = "needs a newer version of this program.";
    }
    if (!why) {
        struct stat st;
        mkdir(at, 0755);
        bool had = !stat(tex, &st);
        if (had && rename(tex, old)) why = "could not be written to the mods folder.";
        else if ((m->textures && rename(fresh, tex)) || !write_ini(id, u.ini, strlen(u.ini))) {
            why = "could not be written to the mods folder.";
            remove_tree(tex);
            if (had) rename(old, tex);
        } else if (m->textures) each_words(u.to, at);
        if (why) rmdir(at);  // (nothing was there before: nothing now)
    }
    remove_tree(u.to);
    if (!why) remove_tree(old);
    free(u.ini);
    return why;
}

static void *get_thread(void *arg) {
    (void)arg;
    for (;;) {
        pthread_mutex_lock(&g_lock);
        if (!g_nwant) { g_getting = false; pthread_mutex_unlock(&g_lock); return NULL; }
        Entry *p = find(g_want[0]), e = p ? *p : (Entry){0};
        g_nwant--;
        memmove(g_want[0], g_want[1], sizeof g_want[0] * (size_t)g_nwant);
        pthread_mutex_unlock(&g_lock);
        if (!p) continue;
        char why[200] = "", path[1200], sum[65];
        const char *no = NULL;
        size_t n = 0;
        StoreMod m;
        if (e.listed) {
            snprintf(path, sizeof path, "%s/cache/mods/%s.zip", rt_data_root(), e.m.id);
            char most[24];
            snprintf(most, sizeof most, "%llu", (unsigned long long)e.m.size);
            char *z = fetch(e.url, path, most) ? read_all(path, MOST_MOD, &n) : NULL;
            remove(path);
            if (!z) snprintf(why, sizeof why, "%s could not be downloaded.", e.m.name);
            else if (sha256_hex((const uint8_t *)z, n, sum), n != e.m.size || strcmp(sum, e.sha))
                snprintf(why, sizeof why, "The download of %s was damaged. Try it again.", e.m.name);
            else no = install(e.m.id, (const uint8_t *)z, n, &m);
            free(z);
        } else if (!e.own || !read_ini(e.own, &m)) no = "could not be downloaded.";
        else if (!write_ini(e.m.id, e.own, strlen(e.own))) no = "could not be written to the mods folder.";
        if (no) snprintf(why, sizeof why, "%s %s", e.m.name, no);
        bool ok = !why[0];
        pthread_mutex_lock(&g_lock);
        p = find(e.m.id);
        p->m.busy = false;
        bool was_here = p->m.here;
        if (ok) take(p, &m), p->m.here = true, mark_newer(p);
        pthread_mutex_unlock(&g_lock);
        problem(why);
        if (!ok) continue;
        LOG("[mods] %s %s installed%s\n", m.name, m.version, e.listed ? "" : " (the program's own copy)");
        if (!was_here) store_set_on(m.id, true), settings_save();
    }
}

void store_get(const char *id) {
    pthread_mutex_lock(&g_lock);
    Entry *e = find(id);
    bool go = false;
    if (e && !e->m.busy && g_nwant < STORE_MAX) {
        e->m.busy = true;
        snprintf(g_want[g_nwant++], sizeof g_want[0], "%s", id);
        go = !g_getting;
        g_getting = true;
    }
    pthread_mutex_unlock(&g_lock);
    pthread_t t;
    if (!go) return;
    if (pthread_create(&t, NULL, get_thread, NULL) == 0) pthread_detach(t);
    else get_thread(NULL);
}

void store_remove(const char *id) {
    char p[300];
    pthread_mutex_lock(&g_lock);
    Entry *e = find(id);
    bool go = e && e->m.here && !e->m.busy;
    if (go) {
        put_on(&e->m, false);
        put_in_list(g_settings.store_mods_off, sizeof g_settings.store_mods_off, e->m.id, false);
        snprintf(p, sizeof p, "%s/%s/mod.ini", mods_folder(), e->m.id);
        remove(p);
        snprintf(p, sizeof p, "%s/%s/textures", mods_folder(), e->m.id);
        if (e->m.textures) remove_tree(p);
        snprintf(p, sizeof p, "%s/%s", mods_folder(), e->m.id);
        if (e->m.textures) each_words(p, NULL);
        rmdir(p);  // (something of the player's in it: it stays)
        e->m.here = e->m.newer = false;
        LOG("[mods] %s removed\n", e->m.name);
        if (!e->own && !e->listed) memmove(e, e + 1, sizeof *e * (size_t)(g_e + --g_n - e));
    }
    pthread_mutex_unlock(&g_lock);
    if (go) settings_save();
}

void store_set_on(const char *id, bool on) {
    pthread_mutex_lock(&g_lock);
    Entry *e = find(id);
    if (e && e->m.here) {
        put_on(&e->m, on);
        for (int i = 0; on && i < g_n; i++) {  // (one or the other)
            StoreMod *o = &g_e[i].m;
            if (o == &e->m || !o->here || (strcmp(o->not_with, e->m.id) && strcmp(e->m.not_with, o->id))) continue;
            put_on(o, false);
        }
    }
    pthread_mutex_unlock(&g_lock);
}

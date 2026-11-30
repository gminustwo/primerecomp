#define _GNU_SOURCE  // (fileno, mkdtemp in the test)
// PrimeRecomp's own metadata (runtime/savemeta.h): achievements and the latest play's completion in one file beside
// the game's save, save/save_0/primerecomp.dat.
//
// The format is little-endian and versioned:
//   0  "PRMETA1\n"      8
//   8  version          4
//   12 total size       4
//   16 payload CRC32    4
//   20 payload
// The payload holds the achievement list (id + time) and, when there is one, the Completion record. A change to one
// section keeps the other: both writes go through one read-modify-write under one lock.
//
// The file belongs to the save: it is only written while save/save_0/save.bin exists, so SaveServ never sees a
// metadata-only save. Changes made before the game's first save are held in memory and flushed by
// runtime/services/fs.c's Commit (savemeta_flush). A save imported in the start screen replaces the file with it
// (strict per-save: what a save never had starts empty).
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#ifndef _WIN32
#include <unistd.h>
#endif

#include "completion.h"
#include "paths.h"
#include "saveimport.h"
#include "savemeta.h"

#ifdef SAVEMETA_TEST
#define META_REPLACE(from, to) (remove(to), rename((from), (to)) == 0)
#else
#include "platform.h"
#define META_REPLACE(from, to) plat_replace_file((from), (to))
#endif

#define META_MAGIC "PRMETA1\n"
#define META_MAGIC_LEN 8
#define META_VERSION 1
#define META_MAX_FILE (1u << 20)

static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static SaveMeta g_meta;
static bool g_loaded, g_exists, g_dirty, g_migrated, g_file_bad;

// ------------------------------------------------------------------ paths
const char *savemeta_path(void) {
    static char p[1200];
    const char *e = getenv("LARECOMP_META_FILE");  // (tests)
    if (e && *e) snprintf(p, sizeof p, "%s", e);
    else snprintf(p, sizeof p, "%s/save_0/primerecomp.dat", saves_dir());
    return p;
}

static void slot_dir(char *out, size_t n) { snprintf(out, n, "%s/save_0", saves_dir()); }

bool savemeta_has_save(void) {
    char p[1200];
    struct stat st;
    snprintf(p, sizeof p, "%s/save_0/save.bin", saves_dir());
    return stat(p, &st) == 0;
}

static void old_path(char *out, size_t n, const char *env, const char *name) {
    const char *e = env ? getenv(env) : NULL;
    if (e && *e) snprintf(out, n, "%s", e);
    else snprintf(out, n, "%s/%s", rt_data_root(), name);
}

// ------------------------------------------------------------------ bytes
static void put8(uint8_t *b, size_t *n, uint8_t v) { b[(*n)++] = v; }
static void put32(uint8_t *b, size_t *n, uint32_t v) {
    b[(*n)++] = (uint8_t)v, b[(*n)++] = (uint8_t)(v >> 8), b[(*n)++] = (uint8_t)(v >> 16),
    b[(*n)++] = (uint8_t)(v >> 24);
}
static void put64(uint8_t *b, size_t *n, uint64_t v) {
    for (int i = 0; i < 8; i++) b[(*n)++] = (uint8_t)(v >> (8 * i));
}
static void putf64(uint8_t *b, size_t *n, double d) {
    uint64_t u;
    memcpy(&u, &d, sizeof u);
    put64(b, n, u);
}
static uint8_t get8(const uint8_t *b, size_t *n, size_t max, bool *ok) {
    if (*n >= max) { *ok = false; return 0; }
    return b[(*n)++];
}
static uint32_t get32(const uint8_t *b, size_t *n, size_t max, bool *ok) {
    if (*n + 4 > max) { *ok = false; return 0; }
    uint32_t v = (uint32_t)b[*n] | (uint32_t)b[*n + 1] << 8 | (uint32_t)b[*n + 2] << 16 | (uint32_t)b[*n + 3] << 24;
    *n += 4;
    return v;
}
static uint64_t get64(const uint8_t *b, size_t *n, size_t max, bool *ok) {
    if (*n + 8 > max) { *ok = false; return 0; }
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) v |= (uint64_t)b[*n + (size_t)i] << (8 * i);
    *n += 8;
    return v;
}
static double getf64(const uint8_t *b, size_t *n, size_t max, bool *ok) {
    uint64_t u = get64(b, n, max, ok);
    double d;
    memcpy(&d, &u, sizeof d);
    return d;
}
static uint32_t crc32(const uint8_t *p, size_t n) {
    uint32_t c = 0xffffffffu;
    for (size_t i = 0; i < n; i++) {
        c ^= p[i];
        for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xedb88320u & (0u - (c & 1u)));
    }
    return ~c;
}

// ------------------------------------------------------------------ old files (one-time migration)
static bool old_achievements(SaveMeta *m) {
    char path[1200], line[256], id[SAVEMETA_ID_MAX];
    old_path(path, sizeof path, "LARECOMP_ACHIEVEMENTS_FILE", "achievements.txt");
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    bool any = false;
    while (fgets(line, sizeof line, f)) {
        long long when;
        if (sscanf(line, "%63s %lld", id, &when) != 2 || when <= 0) continue;
        bool dup = false;
        for (int i = 0; i < m->n_ach; i++) dup |= !strcmp(m->ach[i].id, id);
        if (dup || m->n_ach == SAVEMETA_MAX_ACH) continue;
        snprintf(m->ach[m->n_ach].id, sizeof m->ach[m->n_ach].id, "%s", id);
        m->ach[m->n_ach++].when = (int64_t)when;
        any = true;
    }
    fclose(f);
    return any;
}

static bool old_completion(SaveMeta *m) {
    char path[1200], line[256];
    old_path(path, sizeof path, "LARECOMP_COMPLETION_FILE", "completion.txt");
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    Completion c;
    memset(&c, 0, sizeof c);
    c.difficulty = -1;
    int got = 0;
    while (fgets(line, sizeof line, f)) {
        long long ll;
        unsigned u;
        if (sscanf(line, "when %lld", &ll) == 1) c.when = ll, got++;
        else if (sscanf(line, "difficulty %d", &c.difficulty) == 1) {}
        else if (sscanf(line, "play_time %lf", &c.play_time) == 1) {}
        else if (sscanf(line, "items %d%%", &c.items_pct) == 1) {}
        else if (sscanf(line, "missiles %d", &c.missiles) == 1) {}
        else if (sscanf(line, "energy_tanks %d", &c.energy_tanks) == 1) {}
        else if (sscanf(line, "power_bombs %d", &c.power_bombs) == 1) {}
        else if (sscanf(line, "upgrades %x", &u) == 1) c.upgrades = u;
        else if (sscanf(line, "artifacts %x", &u) == 1) c.artifacts = (uint16_t)u;
        else if (sscanf(line, "scans %d/%d", &c.scans_done, &c.scans_total) == 2) {}
        else {
            int a, v, t, mapped;
            if (sscanf(line, "area %d %d/%d %d", &a, &v, &t, &mapped) == 4 && a >= 0 && a < COMPLETION_AREAS)
                c.rooms_visited[a] = v, c.rooms_total[a] = t, c.mapped[a] = mapped != 0;
        }
    }
    fclose(f);
    if (!got) return false;
    m->completion = c, m->has_completion = true;
    return true;
}

// ------------------------------------------------------------------ read / write
static bool read_file(const char *path, uint8_t **out, size_t *size) {
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    if (fseek(f, 0, SEEK_END)) { fclose(f); return false; }
    long end = ftell(f);
    if (end < 0 || (unsigned long)end > META_MAX_FILE) { fclose(f); return false; }
    if (fseek(f, 0, SEEK_SET)) { fclose(f); return false; }
    uint8_t *b = malloc((size_t)end ? (size_t)end : 1);
    bool ok = b && fread(b, 1, (size_t)end, f) == (size_t)end;
    if (!ok) free(b);
    fclose(f);
    *out = b, *size = (size_t)end;
    return ok;
}

static bool parse(const uint8_t *b, size_t size, SaveMeta *m) {
    if (size < 20 || memcmp(b, META_MAGIC, META_MAGIC_LEN)) return false;
    size_t n = META_MAGIC_LEN;
    bool ok = true;
    uint32_t version = get32(b, &n, size, &ok);
    uint32_t total = get32(b, &n, size, &ok);
    uint32_t crc = get32(b, &n, size, &ok);
    if (!ok || version != META_VERSION || total != size || crc32(b + 20, size - 20) != crc) return false;
    memset(m, 0, sizeof *m);
    uint32_t na = get32(b, &n, size, &ok);
    if (!ok || na > SAVEMETA_MAX_ACH) return false;
    for (uint32_t i = 0; i < na; i++) {
        uint8_t idlen = get8(b, &n, size, &ok);
        if (!ok || idlen == 0 || idlen >= SAVEMETA_ID_MAX || n + idlen > size) return false;
        memcpy(m->ach[i].id, b + n, idlen);
        m->ach[i].id[idlen] = 0;
        n += idlen;
        m->ach[i].when = (int64_t)get64(b, &n, size, &ok);
        if (!ok) return false;
    }
    m->n_ach = (int)na;
    uint8_t has = get8(b, &n, size, &ok);
    if (!ok) return false;
    if (has) {
        Completion *c = &m->completion;
        memset(c, 0, sizeof *c);
        c->when = (int64_t)get64(b, &n, size, &ok);
        c->difficulty = (int)get32(b, &n, size, &ok);
        c->play_time = getf64(b, &n, size, &ok);
        c->items_pct = (int)get32(b, &n, size, &ok);
        c->missiles = (int)get32(b, &n, size, &ok);
        c->energy_tanks = (int)get32(b, &n, size, &ok);
        c->power_bombs = (int)get32(b, &n, size, &ok);
        c->upgrades = get32(b, &n, size, &ok);
        c->artifacts = (uint16_t)get32(b, &n, size, &ok);
        c->scans_done = (int)get32(b, &n, size, &ok);
        c->scans_total = (int)get32(b, &n, size, &ok);
        for (int a = 0; a < COMPLETION_AREAS; a++) {
            c->rooms_visited[a] = (int)get32(b, &n, size, &ok);
            c->rooms_total[a] = (int)get32(b, &n, size, &ok);
            c->mapped[a] = get8(b, &n, size, &ok) != 0;
        }
        if (!ok) return false;
        m->has_completion = true;
    }
    return true;
}

static size_t serialise(const SaveMeta *m, uint8_t *b, size_t cap) {
    enum { META_MAX_PAYLOAD = 16384 };
    uint8_t payload[META_MAX_PAYLOAD];
    size_t n = 0;
    put32(payload, &n, (uint32_t)m->n_ach);
    for (int i = 0; i < m->n_ach; i++) {
        size_t l = strlen(m->ach[i].id);
        if (l == 0 || l >= SAVEMETA_ID_MAX || n + 1 + l + 8 > sizeof payload) return 0;
        put8(payload, &n, (uint8_t)l);
        memcpy(payload + n, m->ach[i].id, l);
        n += l;
        put64(payload, &n, (uint64_t)m->ach[i].when);
    }
    put8(payload, &n, m->has_completion ? 1 : 0);
    if (m->has_completion) {
        const Completion *c = &m->completion;
        if (n + 8 + 4 + 8 + 4 * 4 + 4 + 4 + 4 + 4 + COMPLETION_AREAS * (4 + 4 + 1) > sizeof payload) return 0;
        put64(payload, &n, (uint64_t)c->when);
        put32(payload, &n, (uint32_t)c->difficulty);
        putf64(payload, &n, c->play_time);
        put32(payload, &n, (uint32_t)c->items_pct);
        put32(payload, &n, (uint32_t)c->missiles);
        put32(payload, &n, (uint32_t)c->energy_tanks);
        put32(payload, &n, (uint32_t)c->power_bombs);
        put32(payload, &n, c->upgrades);
        put32(payload, &n, c->artifacts);
        put32(payload, &n, (uint32_t)c->scans_done);
        put32(payload, &n, (uint32_t)c->scans_total);
        for (int a = 0; a < COMPLETION_AREAS; a++) {
            put32(payload, &n, (uint32_t)c->rooms_visited[a]);
            put32(payload, &n, (uint32_t)c->rooms_total[a]);
            put8(payload, &n, c->mapped[a] ? 1 : 0);
        }
    }
    if (n + 20 > cap) return 0;
    memcpy(b, META_MAGIC, META_MAGIC_LEN);
    size_t h = META_MAGIC_LEN;
    put32(b, &h, META_VERSION);
    put32(b, &h, (uint32_t)(n + 20));
    put32(b, &h, crc32(payload, n));
    memcpy(b + 20, payload, n);
    return n + 20;
}

static bool write_locked(void) {
    if (!g_dirty) return true;
    if (!savemeta_has_save()) return true;  // (held for the first save: no metadata-only save for SaveServ)
    const char *path = savemeta_path();
    char dir[1200], tmp[1210];
    slot_dir(dir, sizeof dir);
    mkdir(dir, 0755);  // (save.bin is already in it; harmless where it exists)
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    uint8_t *buf = malloc(META_MAX_FILE);
    if (!buf) { g_file_bad = true; return false; }
    size_t size = serialise(&g_meta, buf, META_MAX_FILE);
    bool ok = size != 0;
    FILE *f = ok ? fopen(tmp, "wb") : NULL;
    ok = ok && f && fwrite(buf, 1, size, f) == size;
    if (f) {
        if (fflush(f)) ok = false;
#ifndef _WIN32
        if (ok && fsync(fileno(f))) ok = false;
#endif
        if (fclose(f)) ok = false;
    }
    free(buf);
    if (!ok || !META_REPLACE(tmp, path)) {
        if (f) unlink(tmp);
        g_file_bad = true;
        return false;
    }
    g_dirty = false;
    g_exists = true;
    g_file_bad = false;  // (a corrupt file just got replaced by this good one)
    if (g_migrated) {  // the old root files are no longer the source
        char old[1200], moved[1210];
        old_path(old, sizeof old, "LARECOMP_ACHIEVEMENTS_FILE", "achievements.txt");
        snprintf(moved, sizeof moved, "%s.migrated", old);
        if (!getenv("LARECOMP_ACHIEVEMENTS_FILE")) remove(moved), rename(old, moved);
        old_path(old, sizeof old, "LARECOMP_COMPLETION_FILE", "completion.txt");
        snprintf(moved, sizeof moved, "%s.migrated", old);
        if (!getenv("LARECOMP_COMPLETION_FILE")) remove(moved), rename(old, moved);
        g_migrated = false;
    }
    return true;
}

static void load_locked(void) {
    if (g_loaded) return;
    g_loaded = true;
    memset(&g_meta, 0, sizeof g_meta);
    g_exists = false;
    const char *path = savemeta_path();
    struct stat st;
    bool there = stat(path, &st) == 0;
    if (there && !savemeta_has_save()) {  // (strict per-save: metadata without save.bin is not a save)
        remove(path);
        there = false;
    }
    uint8_t *buf = NULL;
    size_t size = 0;
    if (read_file(path, &buf, &size)) {
        g_exists = true;
        bool ok = parse(buf, size, &g_meta);
        free(buf);
        if (!ok) { g_file_bad = true; memset(&g_meta, 0, sizeof g_meta); }
        return;
    }
    if (there) { g_file_bad = true; return; }  // (there but not readable)
    // (no file yet: the first run after this version brings the old root .txt files in)
    bool a = old_achievements(&g_meta);
    bool c = old_completion(&g_meta);
    if (a || c) {
        g_migrated = true;
        g_dirty = true;
        write_locked();  // (only if a save exists; otherwise kept until its Commit)
    }
}

bool savemeta_read(SaveMeta *out, bool *exists) {
    pthread_mutex_lock(&g_lock);
    load_locked();
    *out = g_meta;
    if (exists) *exists = g_exists;
    bool ok = !g_file_bad;
    pthread_mutex_unlock(&g_lock);
    return ok;
}

bool savemeta_file_error(void) {
    pthread_mutex_lock(&g_lock);
    load_locked();
    bool bad = g_file_bad;
    pthread_mutex_unlock(&g_lock);
    return bad;
}

bool savemeta_write_achievements(const SaveMetaAch *ach, int n) {
    pthread_mutex_lock(&g_lock);
    load_locked();
    if (n < 0) n = 0;
    if (n > SAVEMETA_MAX_ACH) n = SAVEMETA_MAX_ACH;
    memset(g_meta.ach, 0, sizeof g_meta.ach);
    memcpy(g_meta.ach, ach, sizeof *ach * (size_t)n);
    g_meta.n_ach = n;
    g_dirty = true;
    bool ok = write_locked();
    pthread_mutex_unlock(&g_lock);
    return ok;
}

bool savemeta_write_completion(const Completion *c, bool present) {
    pthread_mutex_lock(&g_lock);
    load_locked();
    if (present && c) {
        g_meta.completion = *c, g_meta.has_completion = true;
    } else {
        memset(&g_meta.completion, 0, sizeof g_meta.completion), g_meta.has_completion = false;
    }
    g_dirty = true;
    bool ok = write_locked();
    pthread_mutex_unlock(&g_lock);
    return ok;
}

void savemeta_flush(void) {
    pthread_mutex_lock(&g_lock);
    load_locked();
    write_locked();
    pthread_mutex_unlock(&g_lock);
}

void savemeta_reload(void) {
    pthread_mutex_lock(&g_lock);
    g_loaded = g_exists = g_dirty = g_migrated = g_file_bad = false;
    memset(&g_meta, 0, sizeof g_meta);
    pthread_mutex_unlock(&g_lock);
}

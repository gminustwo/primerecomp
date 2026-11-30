#define _GNU_SOURCE
// Test for runtime/savemeta.c (not part of the app): the one file beside save.bin, the old .txt migration, and the
// rule that changes wait for a save when there is no save.bin yet.
//
//   cc -DSAVEMETA_TEST -Iruntime tools/test_savemeta.c runtime/savemeta.c -o build/test_savemeta -lpthread
//   build/test_savemeta
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "savemeta.h"

static char g_root[1024];
const char *saves_dir(void) { return g_root; }  // (the test's save folder)
const char *rt_data_root(void) { return g_root; }  // (where the old .txt files are)

static void path(char *out, size_t n, const char *rel) { snprintf(out, n, "%s/%s", g_root, rel); }

static void touch(const char *rel, const char *text) {
    char p[1200];
    path(p, sizeof p, rel);
    FILE *f = fopen(p, "wb");
    assert(f);
    if (text) fputs(text, f);
    fclose(f);
}

static void remove_rel(const char *rel) {
    char p[1200];
    path(p, sizeof p, rel);
    remove(p);
}

static bool exists(const char *rel) {
    char p[1200];
    path(p, sizeof p, rel);
    struct stat st;
    return stat(p, &st) == 0;
}

int main(void) {
    char tmpl[] = "/tmp/primerecomp-savemeta-XXXXXX";
    char *d = mkdtemp(tmpl);
    assert(d);
    snprintf(g_root, sizeof g_root, "%s", d);
    char p[1200];
    path(p, sizeof p, "save_0");
    assert(mkdir(p, 0755) == 0);
    char bin[1200];
    path(bin, sizeof bin, "save_0/save.bin");
    touch("save_0/save.bin", "save");

    SaveMeta m;
    bool there;
    savemeta_reload();
    assert(savemeta_read(&m, &there));
    assert(!there && m.n_ach == 0 && !m.has_completion);

    SaveMetaAch a[] = {{"queen", 1700000000}};
    assert(savemeta_write_achievements(a, 1));
    assert(savemeta_read(&m, &there));
    assert(there && m.n_ach == 1 && !strcmp(m.ach[0].id, "queen") && m.ach[0].when == 1700000000);

    Completion c;
    memset(&c, 0, sizeof c);
    c.when = 1700000100;
    c.difficulty = 2;
    c.play_time = 123.5;
    c.items_pct = 42;
    c.scans_done = 7, c.scans_total = 11;
    c.upgrades = 0x12345, c.artifacts = 0x5a5;
    c.rooms_visited[0] = 3, c.rooms_total[0] = 28, c.mapped[0] = true;
    assert(savemeta_write_completion(&c, true));
    assert(savemeta_read(&m, &there));
    assert(there && m.n_ach == 1 && m.has_completion);  // (the achievement list survived)
    assert(m.completion.when == 1700000100 && m.completion.difficulty == 2);
    assert(m.completion.play_time == 123.5 && m.completion.items_pct == 42);
    assert(m.completion.rooms_visited[0] == 3 && m.completion.mapped[0]);

    // An achievement earned before the game's first save is held, not written (SaveServ must not see a metadata-only
    // save); the first save's Commit flushes it.
    unlink(bin);
    SaveMetaAch b[] = {{"queen", 1700000000}, {"escape", 1700000200}};
    assert(savemeta_write_achievements(b, 2));
    savemeta_reload();
    assert(savemeta_read(&m, &there));
    assert(!there && m.n_ach == 0);  // (strict per-save: metadata without save.bin isn't a save)
    touch("save_0/save.bin", "save");
    assert(savemeta_write_achievements(b, 2));  // (now it has a save to go beside)
    unlink(bin);
    SaveMetaAch b2[] = {{"queen", 1700000000}, {"escape", 1700000200}, {"ridley", 1700000300}};
    assert(savemeta_write_achievements(b2, 3));  // (held: no save)
    touch("save_0/save.bin", "save");
    savemeta_flush();  // (the game's Commit)
    savemeta_reload();
    assert(savemeta_read(&m, &there) && m.n_ach == 3);

    // The old root .txt files migrate once, into the save's file.
    remove_rel("save_0/primerecomp.dat");
    touch("achievements.txt", "queen 1700000000\nhive_totem 1700000300\n");
    touch("completion.txt", "when 1700000400\ndifficulty 1\nplay_time 99\nitems 10%%\nscans 3/5\narea 0 2/28 1\n");
    savemeta_reload();
    assert(savemeta_read(&m, &there));
    assert(there && m.n_ach == 2 && m.has_completion);  // (migrated, then written beside the save)
    assert(!strcmp(m.ach[1].id, "hive_totem") && m.completion.items_pct == 10 && m.completion.mapped[0]);
    assert(exists("achievements.txt.migrated") && exists("completion.txt.migrated"));
    assert(exists("save_0/primerecomp.dat"));

    // A corrupt file is an error, not a crash and not a silent empty save.
    touch("save_0/primerecomp.dat", "not a metadata file");
    savemeta_reload();
    assert(!savemeta_read(&m, &there) && savemeta_file_error());

    snprintf(p, sizeof p, "rm -rf %s", g_root);
    system(p);
    puts("savemeta: ok");
    return 0;
}

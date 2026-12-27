// Standalone parser tests: no SDL, graphics driver or game content required.
#include "launcher_cli.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

int main(int argc, char **argv) {
    assert(argc == 2);  // fixture directory, including spaces and non-ASCII characters
    PrimeLaunchOptions o;
    char *normal[] = {"prime", "--play"};
    assert(prime_cli_parse(2, normal, &o) == 0 && o.play && !o.prepare);
    char *both[] = {"prime", "--play", "--preload-shaders"};
    assert(prime_cli_parse(3, both, &o) == 0 && o.play && o.preload);
    char *split[] = {"prime", "--prepare", "--game", argv[1]};
    assert(prime_cli_parse(4, split, &o) == 0 && o.prepare && o.game[0]);
    char game[8192];
    snprintf(game, sizeof game, "--game=%s", argv[1]);
    char *joined[] = {"prime", "--prepare", game};
    assert(prime_cli_parse(3, joined, &o) == 0 && o.prepare);
    char *help[] = {"prime", "--help"};
    assert(prime_cli_parse(2, help, &o) == 0 && o.help);
    char *missing[] = {"prime", "--prepare", "--game"};
    assert(prime_cli_parse(3, missing, &o) == 2);
    char *empty[] = {"prime", "--prepare", "--game="};
    assert(prime_cli_parse(3, empty, &o) == 2);
    char *duplicate[] = {"prime", "--prepare", game, game};
    assert(prime_cli_parse(4, duplicate, &o) == 2);
    char *conflict[] = {"prime", "--prepare", game, "--play"};
    assert(prime_cli_parse(4, conflict, &o) == 2);
    char *keys_only[] = {"prime", "--keys=missing.keys"};  // (no keys options: PrimeRecomp takes no keys)
    assert(prime_cli_parse(2, keys_only, &o) == 2);
    char *folder_keys[] = {"prime", "--prepare", game, "--keys", argv[1]};
    assert(prime_cli_parse(5, folder_keys, &o) == 2);
    char *title_keys[] = {"prime", "--prepare", game, "--title-keys", argv[1]};
    assert(prime_cli_parse(5, title_keys, &o) == 2);
    char *prepared[] = {"prime", "--prepare", game, "--done=recompdata/primerecomp.prepared"};
    assert(prime_cli_parse(4, prepared, &o) == 0 && o.prepare && o.done[0]);
    char *play_done[] = {"prime", "--play", "--done", "recompdata/primerecomp.prepared"};
    assert(prime_cli_parse(4, play_done, &o) == 0 && o.play && o.done[0]);
    char *done_alone[] = {"prime", "--done=recompdata/primerecomp.prepared"};  // (only with --prepare or --play)
    assert(prime_cli_parse(2, done_alone, &o) == 2);
    char mark[8192];  // (in a folder of its own, made for it as the launcher's {data} is)
    snprintf(mark, sizeof mark, "%s/recompdata/primerecomp.prepared", argv[1]);
    struct stat st;
    assert(prime_cli_mark_done(mark, true, "v0") && stat(mark, &st) == 0 && st.st_size > 0);
    assert(prime_cli_mark_done(mark, false, NULL) && stat(mark, &st) != 0);
    // (a file for --game: a .nup package; what's in it is runtime/nup.c's to judge. Any other file is refused)
    const struct { const char *name; int result; } files[] = {{"game.nup", 0}, {"GAME.NUP", 0}, {"game.nsp", 2}, {"nup", 2}};
    for (size_t i = 0; i < sizeof files / sizeof *files; i++) {
        char package[8192];
        snprintf(package, sizeof package, "%s/%s", argv[1], files[i].name);
        FILE *pf = fopen(package, "wb");
        assert(pf && fputs("NUP", pf) >= 0 && !fclose(pf));
        char pkg_arg[8200];
        snprintf(pkg_arg, sizeof pkg_arg, "--game=%s", package);
        char *from_package[] = {"prime", "--prepare", pkg_arg};
        assert(prime_cli_parse(3, from_package, &o) == files[i].result && o.prepare && o.game[0]);
        remove(package);
    }
    char *unknown[] = {"prime", "--unknown"};
    assert(prime_cli_parse(2, unknown, &o) == 2);
    puts("CLI parser tests passed.");
    return 0;
}

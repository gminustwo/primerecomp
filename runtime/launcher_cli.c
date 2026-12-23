#include "launcher_cli.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>  // (strcasecmp)
#include <sys/stat.h>
#include <unistd.h>
#ifdef _WIN32
#include <direct.h>
#endif

bool prime_headless;

static bool path_arg(const char *value, char *out, size_t cap) {
    if (!value || !*value) return false;
#ifdef _WIN32
    return _fullpath(out, value, cap) != NULL;
#else
    char *full = realpath(value, NULL);
    if (!full) {
        char cwd[4096];
        if (!getcwd(cwd, sizeof cwd)) return false;
        int n = value[0] == '/' ? snprintf(out, cap, "%s", value) : snprintf(out, cap, "%s/%s", cwd, value);
        return n >= 0 && (size_t)n < cap;
    }
    bool fits = strlen(full) < cap;
    if (fits) memcpy(out, full, strlen(full) + 1);
    free(full);
    return fits;
#endif
}

int prime_cli_parse(int argc, char **argv, PrimeLaunchOptions *o) {
    memset(o, 0, sizeof *o);
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i], *value = NULL;
        char *dest = NULL;
        if (!strcmp(a, "--prepare")) o->prepare = true;
        else if (!strcmp(a, "--play")) o->play = true;
        else if (!strcmp(a, "--preload-shaders")) o->preload = true;
        else if (!strcmp(a, "--help") || !strcmp(a, "-h")) o->help = true;
        else {
            static const char *const names[] = {"--game", "--data-root", "--done"};
            char *paths[] = {o->game, o->data_root, o->done};
            for (int k = 0; k < 3; k++) {
                size_t n = strlen(names[k]);
                if (!strncmp(a, names[k], n) && (a[n] == '=' || !a[n])) {
                    value = a[n] == '=' ? a + n + 1 : i + 1 < argc ? argv[++i] : NULL;
                    dest = paths[k];
                    break;
                }
            }
            if (!dest && a[0] != '-' && !o->root[0]) dest = o->root, value = a;
            if (!dest || dest[0] || !path_arg(value, dest, sizeof o->game)) {
                fprintf(stderr, "Invalid argument: %s. See --help.\n", a);
                return 2;
            }
        }
    }
    if (o->help) return 0;
    if ((o->prepare && (!o->game[0] || o->play || o->preload || o->root[0])) ||
        (!o->prepare && o->game[0])) {
        fprintf(stderr, "Use --prepare --game=<folder>.\n");
        return 2;
    }
    if (o->done[0] && !o->prepare && !o->play) {
        fprintf(stderr, "--done goes with --prepare or --play.\n");
        return 2;
    }
    struct stat st;  // (a folder with the extracted exefs / romfs, or a .nup package: runtime/nup.c)
    if (o->game[0] && (stat(o->game, &st) || !(S_ISDIR(st.st_mode) || S_ISREG(st.st_mode)))) {
        fprintf(stderr, "The selected game folder or package is unavailable.\n");
        return 2;
    }
    size_t n = strlen(o->game);  // (any other file, like an NSP: refused here, where RecompLauncher shows the reason)
    if (n && S_ISREG(st.st_mode) && (n < 4 || strcasecmp(o->game + n - 4, ".nup"))) {
        fprintf(stderr, "That file can't be used. Choose a .nup package of the game, or the folder with its extracted "
                        "exefs and romfs folders.\n");
        return 2;
    }
    return 0;
}

bool prime_cli_mark_done(const char *path, bool ready, const char *version) {
    if (!path || !*path) return true;
    if (!ready) { remove(path); return true; }
    char dir[4096];
    snprintf(dir, sizeof dir, "%s", path);
    char *s = strrchr(dir, '/');
#ifdef _WIN32
    char *b = strrchr(dir, '\\');
    if (b > s) s = b;
#endif
    if (s && s > dir) {  // (the folder's own folder exists: the launcher's {data} is made before the step starts)
        *s = 0;
#ifdef _WIN32
        _mkdir(dir);
#else
        mkdir(dir, 0755);
#endif
    }
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    bool ok = fprintf(f, "PrimeRecomp %s: Metroid Prime Remastered is set up.\n", version ? version : "") > 0;
    return fclose(f) == 0 && ok;
}

void prime_cli_help(void) {
    puts("PrimeRecomp\n"
         "  --prepare --game=<folder or .nup>\n"
         "      Set up Metroid Prime Remastered v1.0.0 from its extracted exefs and romfs folders, or its .nup\n"
         "      package, without a window; exit 0 when ready. Prints progress <0..1> <message>. Details:\n"
         "      primerecomp-setup.log in the data folder.\n"
         "  --play               Start the prepared game directly.\n"
         "  --preload-shaders    Preload shaders, then play.\n"
         "  --data-root=<path>    Use this data folder for setup, settings and saves.\n"
         "  --done=<file>        With --prepare: write this file once the game is ready. With --play: remove it\n"
         "                       when the game isn't set up any more (a launcher's sign to set it up again).\n"
         "  --help               Show this help.\n");
}

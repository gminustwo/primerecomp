// The game's own pictures, title movie and menu font, read from the player's game files for the start screen
// (runtime/ui/launcher.mm). Metroid Prime Remastered keeps them in its paks (romfs/**/*.pak): an RFRM "PACK" form whose
// table of contents (a TOCC form: ADIR, where each asset is; META, how a texture's data is split and compressed; STRG,
// some assets' names) leads to each asset, itself an RFRM form - TXTR (a texture), FMV0 (a movie: a plain MP4), FONT.
// Nothing of the game ships with PrimeRecomp: all of it comes from the romfs the player set up.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t *rgba;  // w * h * 4, straight alpha, top row first (malloc'd: game_art_free)
    int w, h;
} GameArt;

// A glyph of a FONT: where it sits on its page (pixels, top-left origin) and how it's placed: left, top (the box's
// left edge from the pen and its top above the baseline), w x h (its box), advance - in the font's own pixels.
typedef struct {
    uint32_t cp;
    float x0, y0, x1, y1;
    float left, top, w, h, advance;
} GameGlyph;

typedef struct {
    GameGlyph *g;  // ascending by codepoint (malloc'd: game_font_free)
    int n;
    GameArt page;  // the glyphs' page: a signed distance field in R (0.5: the outline), top row first
} GameFont;

typedef struct GamePak GamePak;

// A pak, its table of contents read (NULL: not there or not a pak; logged as [art])
GamePak *game_pak_open(const char *path);
void game_pak_close(GamePak *p);
// Its assets: how many, the i-th's id, whether that one is there; and whether all of them are in the file (it isn't one
// that was cut short)
int game_pak_count(const GamePak *p);
const uint8_t *game_pak_id(const GamePak *p, int i);
bool game_pak_has(const GamePak *p, const uint8_t id[16]);
bool game_pak_whole(const GamePak *p);
// The texture with that id: level 0 decoded (BC7, RGBA8 or R8 - as grey) to RGBA8
bool game_pak_texture(GamePak *p, const uint8_t id[16], GameArt *out);
// The movie with that id: its MP4 written to the file `out`
bool game_pak_movie(GamePak *p, const uint8_t id[16], const char *out);
// The font with that id: its glyphs on its first page (the Latin ones), the page decoded
bool game_pak_font(GamePak *p, const uint8_t id[16], GameFont *out);

void game_art_free(GameArt *a);
void game_font_free(GameFont *f);

#ifdef __cplusplus
}
#endif

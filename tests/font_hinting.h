#ifndef NV_TEST_FONT_HINTING_H
#define NV_TEST_FONT_HINTING_H

#include <SDL2/SDL_ttf.h>

static void test_font_hinting_natural(TTF_Font *font) {
  if (!font) return;
#if SDL_TTF_VERSION_ATLEAST(2, 0, 18)
  TTF_SetFontHinting(font, TTF_HINTING_LIGHT_SUBPIXEL);
#else
  TTF_SetFontHinting(font, TTF_HINTING_NONE);
#endif
}

#endif

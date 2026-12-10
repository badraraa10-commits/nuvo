// Exercise real plrui helpers; record draw calls without a GPU/video plane.
#include "plrui.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static float op = 0.78f, px[3], alfa, fill[3], glass_density, glass_alpha, glass_edge_alpha;
static float rim_alpha;
static int glass, rims, glassEdges, panels, materials;
static GfxRect bounds;
static GfxRect corRect[16];
static float corRaio[16];
static float corAlpha[16];
static float corColor[16][3];
static int corCalls;
static float rimAlphas[8];
static float rimWidths[8];
static GfxRect corShaderRect[16];
static float corShaderPar[16], corShaderRaio[16];
static float corShaderAlpha[16], corShaderColor[16][3];
static int corShaderCalls;
void gfx_vidro_folha(GfxRect r, float raio, float a) { panels++; alfa = a; }
int ajustes_vidro(void) { return glass; }
float ajustes_vidro_opacidade(void) { return op; }
void ajustes_acento(float *r, float *g, float *b) { *r = .8f; *g = .3f; *b = .1f; }
int ajustes_tinta_foco(void) { return 0; }
int ajustes_idioma(void) { return 0; }
int ajustes_animacoes_reduzidas(void) { return 0; }
const char *i18n(const char *s) { return s; }
int txt_largura(TxtEstilo estilo, const char *s) { return 80; }
float txt_tracking(TxtEstilo estilo, const char *s, int r, int g, int b,
                   float x, float y, float alpha, float tracking) { return 0; }
TxtLinha txt_linha(TxtEstilo estilo, const char *s, int r, int g, int b, int a) {
  return (TxtLinha){ .w = 80, .h = 20 };
}
void txt_desenhar_alpha(TxtLinha l, float x, float y, float a) {}
void gfx_icone(GfxRect r, const char *nome, float cr, float cg, float cb, float ca) {}
int gfx_foco_placa(GfxRect r, float raio, float foco, float a) { return 0; }
void gfx_brilho_topo(GfxRect r, float raio, float alcance,
                     float cr, float cg, float cb, float ca) {}
void gfx_vidro_chip(GfxRect r, float raio, float fundo, float a) {}
void gfx_rect(GfxRect r, GLuint tex, GfxModo modo, float foco,
              float parx, float pary, float raio, float cr, float cg, float cb, float ca) {
  if (modo == GFX_COR && corShaderCalls < (int)(sizeof corShaderRect / sizeof *corShaderRect)) {
    corShaderRect[corShaderCalls] = r;
    corShaderPar[corShaderCalls] = parx;
    corShaderRaio[corShaderCalls] = raio;
    corShaderAlpha[corShaderCalls] = ca;
    corShaderColor[corShaderCalls][0] = cr;
    corShaderColor[corShaderCalls][1] = cg;
    corShaderColor[corShaderCalls][2] = cb;
    corShaderCalls++;
  }
  if (modo != GFX_SOMBRA &&
      (!bounds.w || (r.x >= bounds.x && r.y >= bounds.y && r.x + r.w <= bounds.x + bounds.w &&
                     r.y + r.h <= bounds.y + bounds.h))) {
    fill[0] = cr; fill[1] = cg; fill[2] = cb; alfa = ca;
    px[0] += (cr - px[0]) * ca; px[1] += (cg - px[1]) * ca; px[2] += (cb - px[2]) * ca;
  }
}
void gfx_vidro_painel(GfxRect r, float raio, float fundo, float a) {
  panels++; glass_density = fundo; alfa = a;
}
void gfx_vidro_material(GfxRect r, float raio, float dens, float a) {
  materials++; glass_density = dens; glass_alpha = a; alfa = a;
}
void gfx_vidro_borda(GfxRect r, float raio, float a) { glassEdges++; glass_edge_alpha = a; }
void gfx_vidro_borda_osd(GfxRect r, float raio, float a) { glassEdges++; glass_edge_alpha = a; }
void gfx_cor(GfxRect r, float raio, float cr, float cg, float cb, float ca) {
  if (bounds.w > 0.0f && (r.x < bounds.x || r.y < bounds.y || r.x + r.w > bounds.x + bounds.w ||
      r.y + r.h > bounds.y + bounds.h)) return;
  if (corCalls < (int)(sizeof corRect / sizeof corRect[0])) {
    corRect[corCalls] = r;
    corRaio[corCalls] = raio;
    corAlpha[corCalls] = ca;
    corColor[corCalls][0] = cr;
    corColor[corCalls][1] = cg;
    corColor[corCalls][2] = cb;
  }
  corCalls++;
  px[0] += (cr - px[0]) * ca; px[1] += (cg - px[1]) * ca; px[2] += (cb - px[2]) * ca;
  fill[0] = cr; fill[1] = cg; fill[2] = cb; alfa = ca;
}
void gfx_anel(GfxRect r, float raio, float esp, float cr, float cg, float cb, float ca) {
  if (rims < (int)(sizeof rimAlphas / sizeof rimAlphas[0])) {
    rimAlphas[rims] = ca;
    rimWidths[rims] = esp;
  }
  rims++; rim_alpha = ca; // Rim does not cover the centre pixel.
}
void gfx_sombra_sob(GfxRect s, float foco, float parx, float raio, float cr, float cg, float cb,
                    float ca, GfxRect clip, float raioClip, float a) {}
static void check(int ok, const char *message) {
  if (!ok) { printf("FAIL: %s (alfa=%.4f fill %.3f %.3f %.3f)\n", message, alfa, fill[0], fill[1], fill[2]); exit(1); }
}
static int near(float a, float b) { return fabsf(a - b) < .0001f; }
static void reset(void) {
  px[0] = .62f; px[1] = .66f; px[2] = .74f;
  alfa = -1; rims = glassEdges = panels = materials = 0;
  glass_edge_alpha = 0;
  rim_alpha = 0;
  corCalls = corShaderCalls = 0;
  bounds = (GfxRect){0};
}
static void solid(float a) {
  check(near(alfa, a) && near(fill[0], .141f) && near(fill[1], .149f) && near(fill[2], .173f),
        "shared idle button/hint lost solid #24262C surface");
  check(!rims, "shared surface gained a rim");
}
static void tint(float a) {
  check(near(alfa, (.30f + .45f * op) * a), "video tint ignores opacity/fade");
  check(px[1] > .10f, "video surface opaque over bright frame");
}
// A video button is a translucent island surface even settled on focus: the
// accent survives (same colour as the shared pill), the fill does not.
static void accentVideo(float a) {
  check(near(alfa, (.30f + .45f * op) * a), "focused video button ignores glass opacity");
  check(near(fill[0], .8f) && near(fill[1], .3f) && near(fill[2], .1f),
        "focused video button lost accent");
  check(px[1] > .10f, "focused video button opaque over bright frame");
}
int main(void) {
  GfxRect pill = { 100, 100, 120, 60 };
  const char *keys[] = { "OK" }, *labels[] = { "Play" };
  const float opacity[] = { .60f, .78f, .92f };
  const float fade[] = { 1, .4f };
  for (int i = 0; i < 3; i++) for (int j = 0; j < 2; j++) {
    op = opacity[i]; float a = fade[j];
    reset(); plrui_botao_repouso(pill, a); solid(a);
    reset(); plrui_botao(100, 100, "Send", NULL, 0, a); solid(a);
    reset(); plrui_dicas(keys, labels, 1, 100, 100, 0, a); solid(a);
    reset(); plrui_disco_osd(pill, a);
    check(corCalls == 1 && near(corAlpha[0], .30f * a) &&
          near(corColor[0][0], 31.0f / 255.0f) &&
          near(corColor[0][1], 32.0f / 255.0f) &&
          near(corColor[0][2], 33.0f / 255.0f) && glassEdges == 1,
          "OSD circle fill or rim changed");
    reset(); plrui_botao_repouso_video(pill, a);
    check(corCalls == 1 && near(corAlpha[0], .30f * a) &&
          near(corColor[0][0], 31.0f / 255.0f) &&
          near(corColor[0][1], 32.0f / 255.0f) &&
          near(corColor[0][2], 33.0f / 255.0f) && glassEdges == 1,
          "video pill fill or rim changed");
    reset(); plrui_botao_video(100, 100, "Back", NULL, 0, a);
    check(near(alfa, .30f * a) && near(fill[0], 31.0f / 255.0f),
          "video button fill changed");
    reset(); plrui_botao_video(100, 100, "Back", NULL, .25f, a);
    check(near(alfa, .30f * a * .75f) && near(fill[0], 31.0f / 255.0f),
          "partially focused video button fill changed");
    reset(); plrui_dicas_video(keys, labels, 1, 100, 100, 0, a); tint(a);
    check(!rims, "hint chip gained a rim");
    reset(); bounds = (GfxRect){ 100, 100, plrui_botao_largura("Play", NULL), 60 };
    plrui_botao_video(100, 100, "Play", NULL, 1, a); accentVideo(a);
    reset(); bounds = (GfxRect){ 10, 10, 1180, 308 };
    plrui_material_video(bounds, 36.0f, a);
    { GfxRect idle = { 480, 232, 136, 60 };
      reset();
      bounds = idle; plrui_botao_repouso_video(idle, a);
      check(corCalls == 1 && near(corAlpha[0], .30f * a) &&
            near(corColor[0][0], 31.0f / 255.0f) &&
            near(corColor[0][1], 32.0f / 255.0f) &&
            near(corColor[0][2], 33.0f / 255.0f),
            "idle OSD button fill changed");
      check(glassEdges == 1, "idle button lost rim inside translucent island"); }
    bounds = (GfxRect){ 10, 10, 1180, 308 }; reset();
    plrui_material_video(bounds, 36.0f, a);
    { GfxRect foco = { 480, 232, 136, 60 };
      reset(); bounds = foco; plrui_botao_repouso_video(foco, a);
      check(corCalls == 1 && near(corAlpha[0], .30f * a) &&
            near(corColor[0][0], 31.0f / 255.0f) &&
            near(corColor[0][1], 32.0f / 255.0f) &&
            near(corColor[0][2], 33.0f / 255.0f),
            "focused OSD button idle fill changed");
      reset(); bounds = foco; plrui_pilula_foco_video(foco, a); accentVideo(a); }
    bounds = (GfxRect){0};
  }
  glass = 1;
  reset(); plrui_botao_repouso(pill, .4f);
  check(panels == 1 && near(glass_density, .55f) && near(alfa, .4f), "shared glass panel changed");
  reset(); plrui_botao_repouso_video(pill, .4f);
  check(panels == 1 && near(glass_density, .55f) && near(alfa, .4f), "video glass panel changed");
  reset(); plrui_botao_video(100, 100, "Back", NULL, 0, .4f);
  check(panels == 1 && near(alfa, .4f), "video button glass dispatch changed");
  reset(); plrui_disco_osd(pill, .4f);
  check(materials == 0 && corCalls == 1 && near(corAlpha[0], .12f) &&
        near(corColor[0][0], 31.0f / 255.0f) &&
        near(corColor[0][1], 32.0f / 255.0f) &&
        near(corColor[0][2], 33.0f / 255.0f) && glassEdges == 1,
        "OSD fill must stay #1f2021 at 30% with glass enabled");
  reset(); plrui_disco_osd_hover(pill, .4f, 0);
  check(corCalls == 1 && near(corAlpha[0], .12f) &&
        near(corColor[0][0], 31.0f / 255.0f) &&
        near(corColor[0][1], 32.0f / 255.0f) &&
        near(corColor[0][2], 33.0f / 255.0f) &&
        glassEdges == 1 && near(glass_edge_alpha, .4f),
        "OSD idle circle should use a #1f2021 fill at 30% with layered glass edge");
  reset(); plrui_disco_osd_hover(pill, .4f, 1);
  check(corCalls == 1 && near(corAlpha[0], .4f) && fill[0] == 1.0f &&
        glassEdges == 1 && near(glass_edge_alpha, .4f),
        "OSD hover should restore the white circle with the layered glass edge");
  reset(); plrui_barra(100, 100, 1000, .5f, .7f, 0, NULL, 0, 1);
  check(corCalls == 2 && near(corRect[0].h, 9.36f) && near(corRect[0].y, 98.92f) &&
        corShaderCalls == 1 && near(corShaderRect[0].w, 500.0f) &&
        near(corShaderRect[0].h, 9.36f) &&
        near(corShaderRaio[0], 0.5f) && near(corShaderPar[0], 1.0f),
        "normal progress must be 30% thicker with rounded left and square right ends");
  reset(); plrui_barra(100, 100, 1000, .5f, .7f, 1, NULL, 0, 1);
  check(corCalls == 2 && near(corRect[0].h, 11.52f) &&
        near(corRect[0].y, 97.84f) && corShaderCalls == 1 &&
        near(corShaderRect[0].h, 11.52f),
        "focused progress must be 60% thicker with no circular seek knob");
  reset(); plrui_barra_osd(100, 100, 1000, .5f, .7f, 0, NULL, 0, 1);
  check(materials == 0 && rims == 1 && glassEdges == 1 &&
        corCalls == 2 && near(corRect[0].h, 15.0f) &&
        near(corRect[0].y, 92.5f) && near(corAlpha[0], .45f) &&
        near(corAlpha[1], .92f) &&
        near(corRect[1].x, 598.5f) && near(corRect[1].y, corRect[0].y) &&
        near(corRect[1].h, corRect[0].h) && near(corRect[1].w, 3.0f) &&
        near(corColor[0][0], 1.0f) && near(corColor[0][1], 1.0f) &&
        near(corColor[0][2], 1.0f) &&
        corShaderCalls == 1 && near(corShaderAlpha[0], .68f) &&
        near(corShaderColor[0][0], 1) && near(corShaderColor[0][1], 1) &&
        near(corShaderColor[0][2], 1) && near(rimAlphas[0], .14f) &&
        near(rimWidths[0], 1.0f) && near(glass_edge_alpha, .24f),
        "OSD track should be frosted white with a subtle fill and thin playhead");
  reset(); plrui_barra_osd(100, 100, 1000, .5f, .7f, 1, NULL, 0, 1);
  check(materials == 0 && rims == 1 && glassEdges == 1 && corCalls == 2 &&
        near(corRect[0].h, 15.0f) && near(corRect[0].y, 92.5f) &&
        near(corAlpha[0], .45f) && near(corAlpha[1], 1.0f) &&
        near(corRect[1].y, corRect[0].y) &&
        near(corRect[1].h, corRect[0].h) && near(corRect[1].w, 3.0f) &&
        near(corShaderAlpha[0], .76f) && near(rimAlphas[0], .18f) &&
        near(rimWidths[0], 1.0f) && near(glass_edge_alpha, .24f),
        "focused OSD brightens the fill without thickening the playhead");
  for (int video = 0; video < 2; video++) {
    reset();
    if (video) plrui_dicas_video(keys, labels, 1, 100, 100, 0, .4f);
    else plrui_dicas(keys, labels, 1, 100, 100, 0, .4f);
    check(near(alfa, .09f * .4f) && near(fill[0], 1), "glass hint changed");
    reset();
    if (video) plrui_botao_video(100, 100, "Play", NULL, 1, .4f);
    else plrui_botao(100, 100, "Play", NULL, 1, .4f);
    check(!panels && near(alfa, .4f) && near(fill[0], .8f), "glass focus lost accent");
  }
  puts("plrui_osd_alfa: PASS (shared/video, opacity/fade, glass, accent)");
  return 0;
}

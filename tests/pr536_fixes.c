#include <assert.h>
#include <stdio.h>
#ifdef TEST_SHEET
#include "../src/faixas.c"
static VideoLegendaEstilo style;
static int touched, saved;
VideoLegendaEstilo *player_leg_estilo(void) { return &style; }
void player_leg_estilo_tocou(int fields) { touched |= fields; }
void player_leg_estilo_mudou(void) { saved++; }
static int assActive;
int player_leg_estilo_tocado(int field) { return (touched & field) != 0; }
int assrender_ativo(void) { return assActive; }
int assrender_texto_simples(void) { return !assActive; }
int legfontes_selecionada(int slot) { (void)slot; return -1; }
int player_leg_fonte_definir(int familia) { (void)familia; return 1; }
int player_leg_fonte_local_definir(int indice) { (void)indice; return 1; }
int player_leg_estilo_restaurar(void) { return 1; }
int main(void) {
  ctl = EST_COR_BORDA;
  estEscolher(2);
  assert(style.corBorda == 2 && saved == 1);
  assert(touched & PLR_LEG_COR_BORDA);
  estEscolher(2);
  assert(saved == 1);
  ctl = EST_FONTE;
  estEscolher(TXT_FAMILIA_INTER);
  assert(style.familia == TXT_FAMILIA_INTER);
  ciclarEstilo(4);
  ciclarEstilo(6);
  ciclarEstilo(8);
  assert(touched & PLR_LEG_FUNDO && touched & PLR_LEG_BORDA);
  assert(touched & PLR_LEG_NEGRITO && style.negrito == 1);
  touched = 0;
  estGravar(5, style.posicao);
  assert(!(touched & PLR_LEG_POSICAO));
  estGravar(5, style.posicao + 1);
  assert(touched & PLR_LEG_POSICAO);
  /* ASS uses SF Pro and does not synthesize italic slant in the subtitle face. */
  assActive = 1;
  touched = PLR_LEG_COR_BORDA;
  assert(!estiloPreservadoAss(EST_COR_BORDA));
  assert(!estiloPreservadoAss(EST_FONTE));
  assert(estiloPreservadoAss(4) && estiloPreservadoAss(EST_COR));
  assert(!estiloPreservadoAss(0) && !estiloPreservadoAss(3) && !estiloPreservadoAss(7));
  int fundo = style.fundo;
  ciclarEstilo(4);
  assert(style.fundo != fundo && (touched & PLR_LEG_FUNDO) && !estiloPreservadoAss(4));
  ctl = EST_COR;
  estEscolher(style.cor);
  assert(touched & PLR_LEG_COR);
  puts("PASS sheet authored-ASS override tracking");
}
#else
#include "../src/assrender.c"
int main(void) {
  char caption[] = "{\\fnArial\\b700\\i1\\fscx145\\fscy80\\fsp4\\frz3\\fs42\\t(0,100,\\fscx80)}plain{\\fnOther Face} SF only";
  ASS_Event event = {.Text = caption};
  ASS_Track track = {.events = &event, .n_events = 1};
  ass_fontes_inline_sfpro(&track);
  assert(!strcmp(caption, "{\\b700}plain{} SF only"));

  ASS_Library *library = ass_library_init();
  assert(library);
  assRenderer = ass_renderer_init(library);
  assert(assRenderer);
  assTrack = ass_new_track(library);
  assert(assTrack);
  int index = ass_alloc_style(assTrack);
  ASS_Style *style = &assTrack->styles[index];
  assTrack->default_style = index;
  style->Bold = style->Italic = 1;
  style->FontName = strdup("Arial");
  style->ScaleX = 145; style->ScaleY = 80; style->Spacing = 4; style->Angle = 3;
  int eventIndex = ass_alloc_event(assTrack);
  assert(eventIndex >= 0);
  assTrack->events[eventIndex].Text = strdup(
    "{\\bord6\\xshad3\\yshad2\\blur0\\be0\\4a&H00&\\4c&H000000&\\b700\\i1\\fscx145\\fscy80\\fsp4\\fs42}plain");
  assert(assTrack->events[eventIndex].Text);
  ass_fontes_inline_sfpro(assTrack);
  assert(style->Bold == 1 && style->Italic == 0);
  assert(!strcmp(style->FontName, "SF Pro Display"));
  assert(style->ScaleX == 100 && style->ScaleY == 100);
  assert(style->Spacing == 0 && style->Angle == 0);
  style->BorderStyle = 1;
  style->BackColour = 0x1234567fu;
  style->OutlineColour = 0xabcdef00u;
  style->Shadow = 3;
  PlainAssStyle p = {.outlineRgb = 0xffff00,
    .overrides = PLAIN_ASS_OUTLINE | PLAIN_ASS_BORDER, .border = 2};
  snprintf(p.font, sizeof p.font, "SF Pro Display");
  ass_plain_style_locked(&p);
  assert(!strcmp(style->FontName, "SF Pro Display"));
  assert(style->Shadow == 4 && style->Outline == 0 && style->Blur == 4);
  assert((style->BackColour & 255u) == 0u);
  assert(style->BackColour == 0xffff0000u);
  assert(style->OutlineColour == 0xffff0000u);
  assert(!strstr(assTrack->events[eventIndex].Text, "\\bord"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\xshad"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\yshad"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\blur"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\be"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\4a"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\4c"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\i1"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\fscx"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\fscy"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\fsp"));
  assert(!strstr(assTrack->events[eventIndex].Text, "\\fs"));
  assert(strstr(assTrack->events[eventIndex].Text, "\\b700"));
  p.background = 2; p.overrides |= PLAIN_ASS_BG;
  ass_plain_style_locked(&p);
  assert(style->BorderStyle == 4 && style->BackColour == 174u);
  p.background = 0;
  ass_plain_style_locked(&p);
  assert(style->BorderStyle == 1 && style->BackColour == 0xffff0000u);
  p.overrides = 0;
  ass_plain_style_locked(&p);
  assert(!strcmp(style->FontName, "SF Pro Display"));
  assert(style->BackColour == 0x1234567fu && style->Shadow == 3);
  assert(style->OutlineColour == 0xabcdef00u);
  assTextoSimples = 1;
  PlainAssStyle simple = {.outlineRgb = 0x000000, .border = 2};
  snprintf(simple.font, sizeof simple.font, "SF Pro Display");
  ass_plain_style_locked(&simple);
  assert(style->Outline == 0 && style->Blur == 4 && style->Shadow == 4);
  assert((style->OutlineColour & 255u) == 0u);
  ass_authored_styles_free();
  ass_free_track(assTrack);
  ass_renderer_done(assRenderer);
  ass_library_done(library);
  puts("PASS authored ASS shadow color, alpha, background and reset");
}
#endif

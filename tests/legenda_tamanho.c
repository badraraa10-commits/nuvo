// #439: accept 300% in persisted preferences and preserve the ASS scale.
#include "../src/player.c"
#include <assert.h>
int main(void) {
  player_dir(getenv("NUVIO_DADOS"));
  FILE *f=fopen(prefsArquivo(),"w"); assert(f);
  fputs("leg_tamanho 120\nleg_borda 1\nleg_negrito 0\n",f); fclose(f);
  prefsLer();
  assert(legEstilo.tamanho==160 && legEstilo.borda==2 && legEstilo.negrito==1);
  VideoLegendaEstilo escolhido = legEstilo;
  escolhido.tamanho=170;
  assert(estiloPreparar(&escolhido,-1));
  assert(player_leg_estilo_tocado(PLR_LEG_TAMANHO));
  f=fopen(prefsArquivo(),"w"); assert(f);
  fputs("leg_tamanho 120\nleg_tocado 128\n",f); fclose(f);
  prefsLidas=0; legTocado=PLR_LEG_NADA; legEstilo=*player_leg_estilo_padrao();
  prefsLer();
  assert(legEstilo.tamanho==120);
  f=fopen(prefsArquivo(),"w"); assert(f); fputs("leg_tamanho 300\n",f); fclose(f);
  prefsLidas=0; legTocado=PLR_LEG_NADA; legEstilo=*player_leg_estilo_padrao();
  prefsLer();
  fprintf(stderr,"300%% preference: %d\n",legEstilo.tamanho);
  assert(legEstilo.tamanho==300); assert(escalaFonteAss()==2.5);
  return 0;
}

// Session transport fixtures retain one profile generation and no logo assets.
#include "stub_perfisessao.h"
#include <stdio.h>
void perfis_invalidar_sessao(void) {}
void dados_sincronizar_logo(void) {}
void dados_erro_sessao_gravacao(char *dst, unsigned tam) {
  if (dst && tam) snprintf(dst, tam, "stage=mock errno=5");
}

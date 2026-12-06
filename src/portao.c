// pedro (T9: portoes de contencao)

#include <stddef.h>

#include "portao.h"

void portoes_atualizar(Jogo *j, float dt)
{
    if (j == NULL || !j->ativo || dt <= 0.0f) {
        return;
    }

    j->relogio_portoes += dt;

    /* volta ao inicio do ciclo guardando a sobra, para nao acumular atraso */
    while (j->relogio_portoes >= 2.0f * DURACAO_PORTAO) {
        j->relogio_portoes -= 2.0f * DURACAO_PORTAO;
    }
}

bool portoes_abertos(const Jogo *j)
{
    return j != NULL && j->relogio_portoes < DURACAO_PORTAO;
}

/* A regra do portao ocupado (spec 2.10) fica nos movimentos: entregador e zumbis
   testam apenas a celula de DESTINO. Quem esta no portao quando ele fecha pode
   sair, mas nao consegue entrar de novo ate reabrir. */

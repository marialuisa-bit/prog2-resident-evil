// pedro (T9: portoes de contencao)

#ifndef PORTAO_H
#define PORTAO_H

#include "tipos.h"

/* Avanca o ciclo unico dos portoes (spec 2.10): abertos por DURACAO_PORTAO,
   fechados por DURACAO_PORTAO, e repete. Chamar ANTES dos movimentos.
   O menu pausa o ciclo porque o laco so chama esta funcao durante a partida. */
void portoes_atualizar(Jogo *j, float dt);

/* true na metade aberta do ciclo. */
bool portoes_abertos(const Jogo *j);

#endif

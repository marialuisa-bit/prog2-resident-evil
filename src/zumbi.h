// yago

#ifndef ZUMBI_H
#define ZUMBI_H

#include <stdbool.h>
#include "tipos.h"

/* Verifica se 'destino' e transitavel para um zumbi (spec 2.9 e 2.10):
   dentro dos limites, diferente de CEL_PAREDE e, se for CEL_PORTAO, aberto.
   Testar apenas 'destino' garante que um zumbi sobre um portao que acabou
   de fechar possa sair para uma celula vizinha valida, sem reentrar depois. */
bool zumbi_celula_transitavel(const Jogo *j, Pos destino);

/* Reposiciona todos os zumbis em 'pos_inicial', iguala 'pos_anterior', zera
   'tempo_desde_passo' (garantindo 0,5 s antes do 1o passo) e sorteia uma
   direcao inicial valida (ou DIR_NENHUMA se cercado).
   Usar no carregamento da fase (jogo.c) e apos colisao (T11, spec 2.12).
   Observacao: srand() deve ser chamado uma unica vez no inicio do programa. */
void zumbis_inicializar(Jogo *j);

/* Atualiza 'pos_anterior' no inicio do frame (spec 2.11) e avanca o
   temporizador de movimento em 'dt'. A cada INTERVALO_ZUMBI (0,5 s = 2 blocos/s),
   executa 1 passo seguindo em frente, evitando reversao imediata e permitindo
   retorno apenas em becos sem saida (spec 2.9).
   Extra opcional (spec secao 3): com j->zumbis_inteligentes ligado, o zumbi que enxerga o
   entregador na mesma linha ou coluna, sem parede nem portao fechado no caminho, anda na
   direcao dele. A velocidade continua sendo 2 blocos/s. */
void zumbis_atualizar(Jogo *j, float dt);

#endif

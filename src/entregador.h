// thales (Pessoa A - T6: Movimento do entregador)

#ifndef ENTREGADOR_H
#define ENTREGADOR_H

#include <stdbool.h>
#include "tipos.h"

/* Retorna o intervalo minimo (em segundos) entre passos bem-sucedidos
   de acordo com a quantidade atual de kits na pilha (spec 2.6, Tabela 2):
   0 kits -> 0.25 s (4 blocos/s)
   1 kit  -> 0.33 s (3 blocos/s)
   2 kits -> 0.50 s (2 blocos/s)
   3 kits -> 1.00 s (1 bloco/s) */
float entregador_intervalo_passo(int qtd_pilha);

/* Verifica se 'destino' e transitavel para o entregador (spec 2.6 e 2.10):
   dentro dos limites da grade, diferente de CEL_PAREDE e, se for CEL_PORTAO,
   somente quando os portoes estiverem abertos.
   Testar apenas o destino permite que o entregador saia de um portao que
   fechou enquanto ele o ocupava, sem poder reentrar depois (spec 2.10). */
bool entregador_celula_transitavel(const Jogo *j, Pos destino);

/* Atualiza a movimentacao discreta do entregador a cada frame (spec 2.6 e 2.11):
   - Registra pos_anterior no inicio do frame (para deteccao de troca de aresta).
   - Avanca tempo_desde_passo com 'dt'.
   - Le teclado (WASD ou Setas) com prioridade fixa: Cima(W), baixo(S), esquerda(A), direita(D).
   - Se o intervalo minimo ja foi cumprido e a celula vizinha for transitavel,
     move 1 bloco, zera tempo_desde_passo e retorna true.
   - Tentativa bloqueada nao altera a posicao nem zera o temporizador. */
bool entregador_atualizar_movimento(Jogo *j, float dt);

#endif
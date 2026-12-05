// thales (Pessoa A - T7: Kits e pilha)

#ifndef KITS_H
#define KITS_H

#include <stdbool.h>
#include "tipos.h"

/* Executa uma unica interacao com a tecla ESPACO (spec 2.7 e 2.8):
   - Usa IsKeyPressed(KEY_SPACE) para garantir exatamente 1 acao por toque,
     sem repetir enquanto a tecla estiver segurada.
   - Prioridade na celula atual do entregador:
     1) Se estiver sobre um abrigo (CEL_ABRIGO_A/B/C): tenta entregar o kit
        do topo da pilha (LIFO). Se compatível, desempilha, marca o kit como
        KIT_ENTREGUE e soma PONTOS_ENTREGA (+100). Se carga vazia ou tipo
        incompativel, exibe o motivo no HUD sem penalidade.
     2) Caso contrario, se houver um kit no chao naquela celula: tenta coletar
        e empilhar no topo (ate MAX_PILHA = 3). Se carga cheia, avisa no HUD.
   - Retorna true se uma coleta ou entrega foi concluida com sucesso. */
bool kits_atualizar_interacao(Jogo *j);

/* Devolve todos os kits que estao atualmente transportados na pilha de volta
   as suas posicoes originais no chao (KIT_NO_CHAO) e esvazia a pilha.
   Utilizado pela T11 apos colisao com zumbi (spec 2.8 e 2.12). */
void kits_devolver_transportados(Jogo *j);

/* Restaura TODOS os kits da fase (inclusive os ja entregues) para o estado
   KIT_NO_CHAO e esvazia a pilha do entregador.
   Utilizado pela T11 ao reiniciar a fase por esgotamento de tempo (spec 2.13). */
void kits_resetar_todos(Jogo *j);

#endif
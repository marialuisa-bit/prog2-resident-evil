// miguel (T10: deteccao de contato entre o entregador e os zumbis)

#ifndef COLISAO_H
#define COLISAO_H

#include <stdbool.h>
#include "tipos.h"

/* Retorna true se, neste quadro, o entregador encostou em algum zumbi (spec 2.11):
   1) os dois terminaram o quadro na mesma celula; ou
   2) os dois trocaram de lugar: o entregador foi para a celula onde o zumbi estava
      e o zumbi foi para a celula onde o entregador estava (cruzamento de aresta).
   Usa 'pos_anterior' do entregador e dos zumbis, que entregador_atualizar_movimento e
   zumbis_atualizar gravam no inicio do quadro. Chamar depois dos dois movimentos e
   passar o resultado para fase_resolver_eventos_iniciais. So le o estado.
   Retorna false se a partida nao estiver ativa. */
bool colisao_detectar_contato(const Jogo *j);

#endif

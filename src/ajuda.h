// tela "Como jogar" (controles, regras, velocidades e pontuacao)

#ifndef AJUDA_H
#define AJUDA_H

#include <stdbool.h>

/* Chamar uma vez por quadro enquanto a tela estiver aberta.
   Retorna true quando o jogador pede para voltar ao menu (ENTER, ESC ou H). */
bool ajuda_atualizar(void);

/* Desenha a tela (chamar dentro do quadro de 1600x880, com o fundo ja limpo). */
void ajuda_desenhar(void);

#endif

// pedro

#ifndef RENDER_H
#define RENDER_H

#include "tipos.h"

/* Desenha a tela da partida: mapa, kits, zumbis, entregador e HUD (spec 2.5).
   Chamar entre BeginDrawing() e EndDrawing(). So le o estado, nunca altera. */
void render_jogo(const Jogo *j);

#endif

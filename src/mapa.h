//malu

#ifndef MAPA_H
#define MAPA_H

#include "tipos.h"

/*
*
* Le o arquivo 'caminho' (ex.: "mapa1.txt") e preenche, dentro de *j:
*   - j->mapa      (alocado com jogo_alocar_mapa(); personagens e kits viram CEL_LIVRE)
 *   - j->tempo_limite
 *   - j->kits / j->qtd_kits       (id = indice; estado = KIT_NO_CHAO; pos_original)
 *   - j->zumbis / j->qtd_zumbis   (pos, pos_anterior e pos_inicial iguais; dir = DIR_NENHUMA;
 *                                  tempo_desde_passo = 0)
 *   - j->entregador.pos e j->entregador.pos_inicial
 *
 * NAO mexe em vidas, pontos, numero_fase nem ativo (isso eh da T3).
 * Retorna true em caso de sucesso.
 * Em caso de falha retorna false e NAO deixa memoria alocada em *j
 * (libera o que alocou e deixa os ponteiros NULL).
 */
bool mapa_carregar(Jogo *j, const char *caminho);

#endif
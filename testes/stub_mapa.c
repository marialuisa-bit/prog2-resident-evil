/* STUB provisorio de mapa_carregar, so para testar a T3 e a T15 sem esperar a T2.
   Segue o contrato descrito em src/mapa.h. NAO entra no jogo: so e compilado por "make teste". */
#include <stdio.h>
#include <stdlib.h>

#include "jogo.h"
#include "mapa.h"

bool mapa_carregar(Jogo *j, const char *caminho)
{
    FILE *f = fopen(caminho, "r");
    if (f == NULL) {
        return false;
    }
    fclose(f);

    j->mapa = jogo_alocar_mapa();
    if (j->mapa == NULL) {
        return false;
    }
    for (int i = 0; i < LINHAS; i++) {
        for (int k = 0; k < COLUNAS; k++) {
            bool borda = (i == 0 || i == LINHAS - 1 || k == 0 || k == COLUNAS - 1);
            j->mapa[i][k] = borda ? CEL_PAREDE : CEL_LIVRE;
        }
    }
    j->mapa[18][2] = CEL_ABRIGO_A;
    j->mapa[18][20] = CEL_ABRIGO_B;
    j->mapa[2][36] = CEL_ABRIGO_C;
    j->mapa[10][10] = CEL_PORTAO;
    j->mapa[18][37] = CEL_SAIDA;

    j->tempo_limite = 240.0f;

    j->qtd_kits = 3;
    j->kits = calloc((size_t)j->qtd_kits, sizeof(Kit));
    j->qtd_zumbis = 2;
    j->zumbis = calloc((size_t)j->qtd_zumbis, sizeof(Zumbi));
    if (j->kits == NULL || j->zumbis == NULL) {
        jogo_liberar_fase(j);
        return false;
    }

    Pos pos_kits[3] = { {1, 10}, {1, 20}, {5, 5} };
    for (int i = 0; i < 3; i++) {
        j->kits[i].id = i;
        j->kits[i].tipo = (TipoKit)i;
        j->kits[i].pos_original = pos_kits[i];
        j->kits[i].estado = KIT_NO_CHAO;
    }

    Pos pos_zumbis[2] = { {8, 15}, {12, 30} };
    for (int i = 0; i < 2; i++) {
        j->zumbis[i].pos = pos_zumbis[i];
        j->zumbis[i].pos_anterior = pos_zumbis[i];
        j->zumbis[i].pos_inicial = pos_zumbis[i];
        j->zumbis[i].dir = DIR_NENHUMA;
        j->zumbis[i].tempo_desde_passo = 0.0f;
    }

    j->entregador.pos.linha = 1;
    j->entregador.pos.coluna = 1;
    j->entregador.pos_inicial = j->entregador.pos;
    return true;
}
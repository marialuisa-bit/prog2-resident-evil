/* Testes da T6: movimento do entregador (spec 2.6 e 2.10). */
#include "jogo.h"
#include "entregador.h"
#include "teclado_falso.h"
#include "util_teste.h"

#define EM(l, c) (j->entregador.pos.linha == (l) && j->entregador.pos.coluna == (c))

/* area livre em volta de (10,10) */
static void preparar(Jogo *j)
{
    for (int l = 6; l <= 14; l++)
        for (int c = 6; c <= 14; c++) j->mapa[l][c] = CEL_LIVRE;
    j->entregador.pos = (Pos){10, 10};
    j->entregador.tempo_desde_passo = TEMPO_PRONTO;
    j->entregador.qtd_pilha = 0;
    j->relogio_portoes = 0.0f;
    soltar_teclas();
}

int main(void)
{
    Jogo jogo, *j = &jogo;
    jogo_inicializar(j);
    if (!jogo_nova_partida(j)) return 1;

    int tecla[] = {KEY_W, KEY_UP, KEY_S, KEY_DOWN, KEY_A, KEY_LEFT, KEY_D, KEY_RIGHT};
    int dl[] = {-1, -1, 1, 1, 0, 0, 0, 0};
    int dc[] = {0, 0, 0, 0, -1, -1, 1, 1};
    bool ok = true;
    for (int i = 0; i < 8; i++) {
        preparar(j);
        teclas[tecla[i]] = 1;
        entregador_atualizar_movimento(j, 0.016f);
        ok = ok && EM(10 + dl[i], 10 + dc[i]);
    }
    CHECK(ok, "WASD e setas movem um bloco de imediato");

    preparar(j);
    entregador_atualizar_movimento(j, 1.0f);
    CHECK(EM(10, 10), "sem tecla fica parado");

    preparar(j);
    teclas[KEY_W] = teclas[KEY_D] = 1;
    entregador_atualizar_movimento(j, 0.016f);
    CHECK(EM(9, 10), "prioridade fixa, sem diagonal");

    float intervalo[] = {0.25f, 0.33f, 0.5f, 1.0f};
    for (int q = 0; q <= MAX_PILHA; q++) {
        preparar(j);
        j->entregador.qtd_pilha = q;
        teclas[KEY_D] = 1;
        entregador_atualizar_movimento(j, 0.016f);
        entregador_atualizar_movimento(j, intervalo[q] - 0.02f);
        bool cedo = EM(10, 11);
        entregador_atualizar_movimento(j, 0.03f);
        printf("  carga %d:", q);
        CHECK(cedo && EM(10, 12), "intervalo entre passos da Tabela 2");
    }

    preparar(j);
    teclas[KEY_D] = 1;
    entregador_atualizar_movimento(j, 0.016f);
    soltar_teclas();
    entregador_atualizar_movimento(j, 0.05f);
    teclas[KEY_S] = 1;
    entregador_atualizar_movimento(j, 0.05f);
    CHECK(EM(10, 11), "soltar ou mudar de direcao nao acelera");

    preparar(j);
    j->mapa[10][11] = CEL_PAREDE;
    teclas[KEY_D] = 1;
    entregador_atualizar_movimento(j, 0.016f);
    CHECK(EM(10, 10), "parede bloqueia");

    preparar(j);
    j->mapa[10][11] = CEL_PORTAO;
    j->relogio_portoes = 5.0f;
    teclas[KEY_D] = 1;
    entregador_atualizar_movimento(j, 0.016f);
    CHECK(EM(10, 10), "portao fechado bloqueia");
    j->relogio_portoes = 1.0f;
    entregador_atualizar_movimento(j, 0.016f);
    CHECK(EM(10, 11), "portao aberto deixa passar");
    j->relogio_portoes = 5.0f;
    j->entregador.tempo_desde_passo = 1.0f;
    entregador_atualizar_movimento(j, 0.016f);
    CHECK(EM(10, 12), "sai de um portao que fechou sobre ele");

    CHECK(!entregador_celula_transitavel(j, (Pos){-1, 0}) &&
          !entregador_celula_transitavel(j, (Pos){0, COLUNAS}), "fora da grade bloqueia");

    jogo_destruir(j);
    return resultado();
}

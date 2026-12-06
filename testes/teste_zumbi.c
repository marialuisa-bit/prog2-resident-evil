// yago
/* Testes da T8: movimentacao dos zumbis (direcao aleatoria, seguir em frente,
   evitar reversao, beco sem saida, 0,5 s inicial, 2 blocos/s, portoes e coexistencia).
   Rodar na raiz do projeto (onde estao mapa1.txt, mapa2.txt...): make teste */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "jogo.h"
#include "zumbi.h"

static int falhas = 0;

#define CHECK(cond, texto)                                         \
    do {                                                           \
        if (cond) { printf("  [OK]    %s\n", texto); }             \
        else      { printf("  [FALHA] %s\n", texto); falhas++; }   \
    } while (0)

static bool pos_igual(Pos a, Pos b)
{
    return a.linha == b.linha && a.coluna == b.coluna;
}

static Pos avancar_dir(Pos p, Direcao d)
{
    switch (d) {
        case DIR_CIMA:     return (Pos){p.linha - 1, p.coluna};
        case DIR_BAIXO:    return (Pos){p.linha + 1, p.coluna};
        case DIR_ESQUERDA: return (Pos){p.linha, p.coluna - 1};
        case DIR_DIREITA:  return (Pos){p.linha, p.coluna + 1};
        default:           return p;
    }
}

/* Cria uma arena limpa cercada por paredes com 'qtd_zumbis' alocados. */
static void montar_arena(Jogo *j, int qtd_zumbis)
{
    jogo_inicializar(j);
    j->mapa = jogo_alocar_mapa();
    for (int l = 0; l < LINHAS; l++) {
        for (int c = 0; c < COLUNAS; c++) {
            bool borda = (l == 0 || l == LINHAS - 1 || c == 0 || c == COLUNAS - 1);
            j->mapa[l][c] = borda ? CEL_PAREDE : CEL_LIVRE;
        }
    }
    j->qtd_zumbis = qtd_zumbis;
    j->zumbis = calloc((size_t)qtd_zumbis, sizeof(Zumbi));
    j->relogio_portoes = 0.0f;
    j->ativo = true;
}

int main(void)
{
    srand(42);
    Jogo j;

    printf("1) Transitabilidade (limites, paredes, abrigos, saida e portoes)\n");
    montar_arena(&j, 1);
    j.mapa[5][5] = CEL_ABRIGO_A;
    j.mapa[5][6] = CEL_ABRIGO_B;
    j.mapa[5][7] = CEL_ABRIGO_C;
    j.mapa[5][8] = CEL_SAIDA;
    j.mapa[5][9] = CEL_PORTAO;

    CHECK(!zumbi_celula_transitavel(NULL, (Pos){2, 2}), "Jogo NULL nao e transitavel");
    CHECK(!zumbi_celula_transitavel(&j, (Pos){-1, 5}), "linha negativa fora dos limites");
    CHECK(!zumbi_celula_transitavel(&j, (Pos){LINHAS, 5}), "linha == LINHAS fora dos limites");
    CHECK(!zumbi_celula_transitavel(&j, (Pos){5, -1}), "coluna negativa fora dos limites");
    CHECK(!zumbi_celula_transitavel(&j, (Pos){5, COLUNAS}), "coluna == COLUNAS fora dos limites");
    CHECK(!zumbi_celula_transitavel(&j, (Pos){0, 0}), "parede bloqueia zumbi");
    CHECK(zumbi_celula_transitavel(&j, (Pos){2, 2}), "piso livre e transitavel");
    CHECK(zumbi_celula_transitavel(&j, (Pos){5, 5}), "abrigo A e transitavel");
    CHECK(zumbi_celula_transitavel(&j, (Pos){5, 6}), "abrigo B e transitavel");
    CHECK(zumbi_celula_transitavel(&j, (Pos){5, 7}), "abrigo C e transitavel");
    CHECK(zumbi_celula_transitavel(&j, (Pos){5, 8}), "saida S e transitavel");

    j.relogio_portoes = 0.0f;
    CHECK(zumbi_celula_transitavel(&j, (Pos){5, 9}), "portao aberto (0.0 s) e transitavel");
    j.relogio_portoes = 3.99f;
    CHECK(zumbi_celula_transitavel(&j, (Pos){5, 9}), "portao aberto (3.99 s) e transitavel");
    j.relogio_portoes = 4.0f;
    CHECK(!zumbi_celula_transitavel(&j, (Pos){5, 9}), "portao fechado (4.0 s) bloqueia zumbi");
    j.relogio_portoes = 7.5f;
    CHECK(!zumbi_celula_transitavel(&j, (Pos){5, 9}), "portao fechado (7.5 s) bloqueia zumbi");
    jogo_destruir(&j);

    printf("2) Inicializacao na fase, sorteio inicial e reposicionamento\n");
    jogo_inicializar(&j);
    CHECK(jogo_nova_partida(&j), "nova partida carrega mapa1.txt");
    bool init_ok = true;
    for (int i = 0; i < j.qtd_zumbis; i++) {
        Zumbi *z = &j.zumbis[i];
        if (!pos_igual(z->pos, z->pos_inicial) ||
            !pos_igual(z->pos_anterior, z->pos_inicial) ||
            z->tempo_desde_passo != 0.0f ||
            z->dir == DIR_NENHUMA ||
            !zumbi_celula_transitavel(&j, avancar_dir(z->pos, z->dir))) {
            init_ok = false;
        }
    }
    CHECK(init_ok, "zumbis do mapa1 iniciam em pos_inicial, t=0 e dir valida");

    j.zumbis[0].pos = (Pos){1, 1};
    j.zumbis[0].tempo_desde_passo = 0.4f;
    zumbis_inicializar(&j);
    CHECK(pos_igual(j.zumbis[0].pos, j.zumbis[0].pos_inicial) &&
          pos_igual(j.zumbis[0].pos_anterior, j.zumbis[0].pos_inicial) &&
          j.zumbis[0].tempo_desde_passo == 0.0f,
          "reposicionamento (spec 2.12) volta para pos_inicial e zera intervalo");
    jogo_destruir(&j);

    montar_arena(&j, 1);
    j.zumbis[0].pos_inicial = (Pos){10, 20};
    bool viu_dir[5] = {false};
    for (int k = 0; k < 200; k++) {
        zumbis_inicializar(&j);
        viu_dir[j.zumbis[0].dir] = true;
    }
    CHECK(viu_dir[DIR_CIMA] && viu_dir[DIR_BAIXO] &&
          viu_dir[DIR_ESQUERDA] && viu_dir[DIR_DIREITA],
          "sorteio inicial cobre todas as 4 direcoes livres");
    jogo_destruir(&j);

    printf("3) Atraso inicial de 0,5 s, velocidade 2 blocos/s e pos_anterior\n");
    montar_arena(&j, 1);
    j.zumbis[0].pos_inicial = (Pos){10, 10};
    j.zumbis[0].pos = (Pos){10, 10};
    j.zumbis[0].pos_anterior = (Pos){10, 10};
    j.zumbis[0].dir = DIR_DIREITA;
    j.zumbis[0].tempo_desde_passo = 0.0f;

    zumbis_atualizar(&j, 0.25f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 10}), "com 0,25 s ainda nao deu o 1o passo");
    zumbis_atualizar(&j, 0.25f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 11}) &&
          pos_igual(j.zumbis[0].pos_anterior, (Pos){10, 10}),
          "com 0,50 s da o 1o passo e preserva pos_anterior no frame");

    zumbis_atualizar(&j, 0.125f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 11}) &&
          pos_igual(j.zumbis[0].pos_anterior, (Pos){10, 11}),
          "frame sem passo iguala pos_anterior a pos atual");

    j.zumbis[0].tempo_desde_passo = 0.0f;
    zumbis_atualizar(&j, 0.625f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 12}),
          "frame de 0,625 s avanca 1 bloco e guarda residuo 0,125 s");
    zumbis_atualizar(&j, 0.375f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 13}),
          "mais 0,375 s completa 1,000 s acumulado (2 blocos/s)");
    jogo_destruir(&j);

    printf("4) Seguir em frente inclusive em intersecoes\n");
    montar_arena(&j, 1);
    j.zumbis[0].pos = (Pos){10, 10};
    j.zumbis[0].pos_anterior = (Pos){10, 10};
    j.zumbis[0].dir = DIR_DIREITA;
    j.zumbis[0].tempo_desde_passo = 0.0f;
    for (int p = 0; p < 5; p++) {
        zumbis_atualizar(&j, 0.5f);
    }
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 15}) &&
          j.zumbis[0].dir == DIR_DIREITA,
          "zumbi atravessa area aberta/intersecoes sem mudar de direcao");
    jogo_destruir(&j);

    printf("5) Bloqueio evitando reversao imediata\n");
    montar_arena(&j, 1);
    j.mapa[10][11] = CEL_PAREDE; /* bloqueia a frente (DIR_DIREITA) */
    bool reverteu = false;
    bool escolheu_cima = false;
    bool escolheu_baixo = false;
    bool andou_no_passo = true;
    for (int k = 0; k < 100; k++) {
        j.zumbis[0].pos = (Pos){10, 10};
        j.zumbis[0].pos_anterior = (Pos){10, 10};
        j.zumbis[0].dir = DIR_DIREITA;
        j.zumbis[0].tempo_desde_passo = 0.0f;
        zumbis_atualizar(&j, 0.5f);

        if (j.zumbis[0].dir == DIR_ESQUERDA) {
            reverteu = true;
        } else if (j.zumbis[0].dir == DIR_CIMA && pos_igual(j.zumbis[0].pos, (Pos){9, 10})) {
            escolheu_cima = true;
        } else if (j.zumbis[0].dir == DIR_BAIXO && pos_igual(j.zumbis[0].pos, (Pos){11, 10})) {
            escolheu_baixo = true;
        } else {
            andou_no_passo = false;
        }
    }
    CHECK(!reverteu && escolheu_cima && escolheu_baixo && andou_no_passo,
          "evita reversao quando ha alternativas e executa passo no mesmo instante");
    jogo_destruir(&j);

    printf("6) Beco sem saida (permite reversao)\n");
    montar_arena(&j, 1);
    j.mapa[9][10] = CEL_PAREDE;
    j.mapa[11][10] = CEL_PAREDE;
    j.mapa[10][11] = CEL_PAREDE;
    j.zumbis[0].pos = (Pos){10, 10};
    j.zumbis[0].pos_anterior = (Pos){10, 10};
    j.zumbis[0].dir = DIR_DIREITA;
    j.zumbis[0].tempo_desde_passo = 0.0f;

    zumbis_atualizar(&j, 0.5f);
    CHECK(j.zumbis[0].dir == DIR_ESQUERDA && pos_igual(j.zumbis[0].pos, (Pos){10, 9}),
          "em beco sem saida reverte para DIR_ESQUERDA e anda imediatamente");
    jogo_destruir(&j);

    printf("7) Totalmente cercado e retomada quando portao abre\n");
    montar_arena(&j, 1);
    j.mapa[9][10] = CEL_PAREDE;
    j.mapa[11][10] = CEL_PAREDE;
    j.mapa[10][9] = CEL_PAREDE;
    j.mapa[10][11] = CEL_PORTAO;
    j.relogio_portoes = 5.0f; /* portao fechado */
    j.zumbis[0].pos = (Pos){10, 10};
    j.zumbis[0].pos_anterior = (Pos){10, 10};
    j.zumbis[0].dir = DIR_DIREITA;
    j.zumbis[0].tempo_desde_passo = 0.0f;

    zumbis_atualizar(&j, 0.5f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 10}) && j.zumbis[0].dir == DIR_NENHUMA,
          "sem saida valida fica parado e tenta no proximo intervalo");

    j.relogio_portoes = 0.0f; /* portao abriu */
    zumbis_atualizar(&j, 0.5f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 11}) && j.zumbis[0].dir == DIR_DIREITA,
          "ao abrir portao retoma movimento no proximo intervalo de 0,5 s");
    jogo_destruir(&j);

    printf("8) Portao fechado sobre o zumbi e coexistencia com kits/abrigos/zumbis\n");
    montar_arena(&j, 2);
    j.mapa[10][10] = CEL_PORTAO;
    j.mapa[9][10] = CEL_PAREDE;
    j.mapa[11][10] = CEL_PAREDE;
    j.mapa[10][9] = CEL_PAREDE;
    j.relogio_portoes = 5.0f; /* portao fechou com o zumbi em cima */
    j.zumbis[0].pos = (Pos){10, 10};
    j.zumbis[0].dir = DIR_DIREITA;
    j.zumbis[0].tempo_desde_passo = 0.0f;

    zumbis_atualizar(&j, 0.5f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 11}),
          "zumbi sobre portao fechado consegue sair para celula vizinha");
    j.mapa[9][11] = CEL_PAREDE;
    j.mapa[11][11] = CEL_PAREDE;
    j.mapa[10][12] = CEL_PAREDE;
    zumbis_atualizar(&j, 0.5f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){10, 11}),
          "depois de sair nao consegue reentrar no portao fechado");

    /* Coexistencia: passar sobre kit, abrigo, saida e outro zumbi */
    j.qtd_kits = 1;
    j.kits = calloc(1, sizeof(Kit));
    j.kits[0].id = 0;
    j.kits[0].tipo = KIT_A;
    j.kits[0].pos_original = (Pos){4, 5};
    j.kits[0].estado = KIT_NO_CHAO;
    j.mapa[4][6] = CEL_ABRIGO_A;
    j.mapa[4][7] = CEL_SAIDA;

    j.zumbis[0].pos = (Pos){4, 4};
    j.zumbis[0].dir = DIR_DIREITA;
    j.zumbis[0].tempo_desde_passo = 0.0f;
    j.zumbis[1].pos = (Pos){4, 5}; /* ocupa mesma celula do kit e onde zumbi 0 vai passar */
    j.zumbis[1].dir = DIR_NENHUMA;
    j.zumbis[1].tempo_desde_passo = -0.25f; /* aguarda 0.75s para nao sair antes do teste */
    j.mapa[3][5] = CEL_PAREDE;
    j.mapa[5][5] = CEL_PAREDE;
    j.mapa[4][4] = CEL_LIVRE;

    zumbis_atualizar(&j, 0.5f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){4, 5}) && pos_igual(j.zumbis[1].pos, (Pos){4, 5}),
          "dois zumbis podem ocupar a mesma celula");
    zumbis_atualizar(&j, 0.5f);
    zumbis_atualizar(&j, 0.5f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){4, 7}) &&
          j.kits[0].estado == KIT_NO_CHAO &&
          j.mapa[4][6] == CEL_ABRIGO_A &&
          j.mapa[4][7] == CEL_SAIDA,
          "zumbi passa sobre kit, abrigo e saida sem modificar esses elementos");

    jogo_destruir(&j);

    printf("11) Extra: zumbis inteligentes perseguem no mesmo corredor\n");
    /* zumbi em (5,5) indo para cima, com o passo prestes a acontecer */
    #define PREPARAR(lig, el, ec) do { montar_arena(&j, 1);                        \
        j.zumbis_inteligentes = (lig);                                              \
        j.entregador.pos = (Pos){ (el), (ec) };                                     \
        j.zumbis[0].pos = j.zumbis[0].pos_anterior = (Pos){ 5, 5 };                 \
        j.zumbis[0].dir = DIR_CIMA; j.zumbis[0].tempo_desde_passo = 0.49f; } while (0)

    PREPARAR(false, 5, 10);
    zumbis_atualizar(&j, 0.02f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){4, 5}), "desligado: segue a propria direcao (cima)");
    jogo_destruir(&j);

    PREPARAR(true, 5, 10);
    zumbis_atualizar(&j, 0.02f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){5, 6}), "ligado, mesma linha: anda para o entregador (direita)");
    jogo_destruir(&j);

    PREPARAR(true, 5, 2);
    zumbis_atualizar(&j, 0.02f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){5, 4}), "ligado, entregador a esquerda: anda para a esquerda");
    jogo_destruir(&j);

    PREPARAR(true, 12, 5);
    zumbis_atualizar(&j, 0.02f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){6, 5}), "ligado, mesma coluna: anda para baixo");
    jogo_destruir(&j);

    PREPARAR(true, 8, 9);
    zumbis_atualizar(&j, 0.02f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){4, 5}), "ligado, fora da linha e da coluna: nao persegue");
    jogo_destruir(&j);

    PREPARAR(true, 5, 10);
    j.mapa[5][7] = CEL_PAREDE;
    zumbis_atualizar(&j, 0.02f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){4, 5}), "parede no caminho: nao persegue");
    jogo_destruir(&j);

    PREPARAR(true, 5, 10);
    j.mapa[5][7] = CEL_PORTAO;
    j.relogio_portoes = DURACAO_PORTAO + 1.0f;      /* portoes fechados */
    zumbis_atualizar(&j, 0.02f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){4, 5}), "portao fechado no caminho: nao persegue");
    jogo_destruir(&j);

    PREPARAR(true, 5, 10);
    j.mapa[5][7] = CEL_PORTAO;
    j.relogio_portoes = 0.0f;                       /* portoes abertos */
    zumbis_atualizar(&j, 0.02f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){5, 6}), "portao aberto no caminho: persegue");
    jogo_destruir(&j);

    PREPARAR(true, 5, 10);
    zumbis_atualizar(&j, 0.02f);                    /* passo para (5,6) */
    zumbis_atualizar(&j, 0.40f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){5, 6}), "perseguindo, continua 1 bloco a cada 0,5 s");
    zumbis_atualizar(&j, 0.10f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){5, 7}), "e da o proximo passo no tempo certo");
    jogo_destruir(&j);

    PREPARAR(true, 5, 5);
    zumbis_atualizar(&j, 0.02f);
    CHECK(pos_igual(j.zumbis[0].pos, (Pos){4, 5}), "na mesma celula do entregador: segue como antes");
    jogo_destruir(&j);
    #undef PREPARAR

    printf("\n%s (%d falha(s))\n", falhas == 0 ? "TODOS OS TESTES PASSARAM" : "HA FALHAS", falhas);
    return falhas == 0 ? 0 : 1;
}

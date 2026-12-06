/* Testes da T10: deteccao de contato entre o entregador e os zumbis (spec 2.11).
   Nao usa mapa nem raylib: monta a partida na mao. Rodar com: make teste */
#include <stdio.h>
#include <string.h>

#include "colisao.h"
#include "util_teste.h"

#define MAX_TESTE 4

/* Monta uma partida minima: so o que colisao_detectar_contato le. */
static void montar(Jogo *j, Zumbi *zs, int qtd)
{
    memset(j, 0, sizeof(*j));
    memset(zs, 0, MAX_TESTE * sizeof(Zumbi));
    j->ativo = true;
    j->zumbis = zs;
    j->qtd_zumbis = qtd;
}

static void entregador_de_para(Jogo *j, int l0, int c0, int l1, int c1)
{
    j->entregador.pos_anterior.linha = l0;
    j->entregador.pos_anterior.coluna = c0;
    j->entregador.pos.linha = l1;
    j->entregador.pos.coluna = c1;
}

static void zumbi_de_para(Zumbi *z, int l0, int c0, int l1, int c1)
{
    z->pos_anterior.linha = l0;
    z->pos_anterior.coluna = c0;
    z->pos.linha = l1;
    z->pos.coluna = c1;
}

int main(void)
{
    Jogo j;
    Zumbi zs[MAX_TESTE];

    printf("Testes da T10 (contato com zumbi)\n");

    printf("1) Sem contato\n");
    montar(&j, zs, 1);
    entregador_de_para(&j, 5, 5, 5, 5);
    zumbi_de_para(&zs[0], 10, 10, 10, 10);
    CHECK(!colisao_detectar_contato(&j), "zumbi longe: sem contato");

    zumbi_de_para(&zs[0], 5, 6, 5, 6);
    CHECK(!colisao_detectar_contato(&j), "zumbi na celula vizinha (parados): sem contato");

    zumbi_de_para(&zs[0], 6, 5, 6, 5);
    CHECK(!colisao_detectar_contato(&j), "zumbi na celula de baixo (parados): sem contato");

    montar(&j, zs, 0);
    entregador_de_para(&j, 5, 5, 5, 5);
    CHECK(!colisao_detectar_contato(&j), "partida sem zumbis: sem contato");

    printf("2) Mesma celula\n");
    montar(&j, zs, 1);
    entregador_de_para(&j, 5, 5, 5, 5);
    zumbi_de_para(&zs[0], 5, 5, 5, 5);
    CHECK(colisao_detectar_contato(&j), "os dois parados na mesma celula: contato");

    entregador_de_para(&j, 5, 4, 5, 5);
    zumbi_de_para(&zs[0], 5, 5, 5, 5);
    CHECK(colisao_detectar_contato(&j), "entregador entra na celula do zumbi parado: contato");

    entregador_de_para(&j, 5, 5, 5, 5);
    zumbi_de_para(&zs[0], 5, 6, 5, 5);
    CHECK(colisao_detectar_contato(&j), "zumbi entra na celula do entregador parado: contato");

    entregador_de_para(&j, 5, 4, 5, 5);
    zumbi_de_para(&zs[0], 4, 5, 5, 5);
    CHECK(colisao_detectar_contato(&j), "os dois chegam na mesma celula vindo de lados diferentes: contato");

    printf("3) Troca de posicoes (cruzamento)\n");
    entregador_de_para(&j, 5, 5, 5, 6);
    zumbi_de_para(&zs[0], 5, 6, 5, 5);
    CHECK(colisao_detectar_contato(&j), "trocaram de lugar na horizontal: contato");

    entregador_de_para(&j, 5, 5, 6, 5);
    zumbi_de_para(&zs[0], 6, 5, 5, 5);
    CHECK(colisao_detectar_contato(&j), "trocaram de lugar na vertical: contato");

    printf("4) Quase contato (nao conta)\n");
    entregador_de_para(&j, 5, 5, 5, 6);
    zumbi_de_para(&zs[0], 5, 4, 5, 5);
    CHECK(!colisao_detectar_contato(&j), "zumbi seguindo logo atras do entregador: sem contato");

    entregador_de_para(&j, 5, 5, 5, 6);
    zumbi_de_para(&zs[0], 4, 5, 5, 5);
    CHECK(!colisao_detectar_contato(&j), "zumbi entra na celula que o entregador acabou de deixar: sem contato");

    entregador_de_para(&j, 5, 5, 5, 6);
    zumbi_de_para(&zs[0], 5, 6, 4, 6);
    CHECK(colisao_detectar_contato(&j),
          "entregador entra na celula do zumbi e o zumbi sai para o lado no mesmo quadro: contato");

    entregador_de_para(&j, 5, 5, 5, 5);
    zumbi_de_para(&zs[0], 5, 5, 6, 5);
    CHECK(!colisao_detectar_contato(&j), "zumbi estava na celula do entregador e saiu: sem contato");

    entregador_de_para(&j, 3, 7, 3, 7);
    zumbi_de_para(&zs[0], 3, 9, 3, 9);
    CHECK(!colisao_detectar_contato(&j), "mesma linha, colunas diferentes: sem contato");
    zumbi_de_para(&zs[0], 8, 7, 8, 7);
    CHECK(!colisao_detectar_contato(&j), "mesma coluna, linhas diferentes: sem contato");

    printf("5) Varios zumbis\n");
    montar(&j, zs, 3);
    entregador_de_para(&j, 5, 5, 5, 6);
    zumbi_de_para(&zs[0], 1, 1, 1, 1);
    zumbi_de_para(&zs[1], 9, 9, 9, 9);
    zumbi_de_para(&zs[2], 2, 2, 2, 2);
    CHECK(!colisao_detectar_contato(&j), "tres zumbis longe: sem contato");

    zumbi_de_para(&zs[2], 5, 6, 5, 6);
    CHECK(colisao_detectar_contato(&j), "so o ultimo zumbi encosta: contato");

    zumbi_de_para(&zs[2], 2, 2, 2, 2);
    zumbi_de_para(&zs[0], 5, 6, 5, 5);
    CHECK(colisao_detectar_contato(&j), "so o primeiro zumbi cruza com o entregador: contato");

    printf("6) Entradas invalidas e partida inativa\n");
    CHECK(!colisao_detectar_contato(NULL), "Jogo NULL: sem contato");

    montar(&j, zs, 1);
    j.zumbis = NULL;
    CHECK(!colisao_detectar_contato(&j), "vetor de zumbis NULL: sem contato");

    montar(&j, zs, 1);
    entregador_de_para(&j, 5, 5, 5, 5);
    zumbi_de_para(&zs[0], 5, 5, 5, 5);
    j.ativo = false;
    CHECK(!colisao_detectar_contato(&j), "partida inativa: sem contato");

    printf("7) A funcao so le o estado\n");
    j.ativo = true;
    Jogo copia = j;
    Zumbi zs_copia[MAX_TESTE];
    memcpy(zs_copia, zs, sizeof(zs));
    colisao_detectar_contato(&j);
    CHECK(memcmp(&copia.entregador, &j.entregador, sizeof(Entregador)) == 0 &&
          memcmp(zs_copia, zs, sizeof(zs)) == 0, "entregador e zumbis nao foram alterados");

    return resultado();
}

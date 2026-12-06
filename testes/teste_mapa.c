/* Testes da T2: leitura do mapa (spec 2.2). Rodar na raiz: make teste */
#include <string.h>

#include "jogo.h"
#include "mapa.h"
#include "util_teste.h"

#define ARQ "teste_mapa.tmp"
#define MAX_LINHAS 32
#define TAM 128

static char linhas[MAX_LINHAS][TAM];
static int qtd;

static void ler_base(void)
{
    FILE *f = fopen("mapa1.txt", "rb");
    qtd = 0;
    while (f != NULL && qtd < MAX_LINHAS && fgets(linhas[qtd], TAM, f) != NULL) {
        linhas[qtd][strcspn(linhas[qtd], "\r\n")] = '\0';
        qtd++;
    }
    if (f != NULL) fclose(f);
}

/* grava as n primeiras linhas e tenta carregar */
static bool tentar(const char *fim_linha, bool quebra_final, int n, const char *primeira)
{
    FILE *f = fopen(ARQ, "wb");
    if (f == NULL) return false;
    for (int i = 0; i < n; i++) {
        fputs(i == 0 && primeira != NULL ? primeira : linhas[i], f);
        if (i < n - 1 || quebra_final) fputs(fim_linha, f);
    }
    fclose(f);

    Jogo j;
    jogo_inicializar(&j);
    bool ok = mapa_carregar(&j, ARQ);
    jogo_liberar_fase(&j);
    return ok;
}

static void trocar(char de, char para)
{
    for (int i = 1; i < qtd; i++)
        for (char *p = linhas[i]; *p != '\0'; p++)
            if (*p == de) *p = para;
}

int main(void)
{
    ler_base();
    CHECK(qtd == LINHAS + 1, "mapa1.txt lido como base");
    CHECK(tentar("\n", true, qtd, NULL), "mapa valido com LF");
    CHECK(tentar("\r\n", true, qtd, NULL), "mapa valido com CRLF");
    CHECK(tentar("\n", false, qtd, NULL), "mapa valido sem quebra no final");
    CHECK(!tentar("\n", true, qtd - 1, NULL), "falta uma linha");
    CHECK(!tentar("\n", true, 0, NULL), "arquivo vazio");
    CHECK(!tentar("\n", true, qtd, "abc"), "tempo nao numerico");
    CHECK(!tentar("\n", true, qtd, "0"), "tempo zero");
    CHECK(!tentar("\n", true, qtd, "-5"), "tempo negativo");

    ler_base(); linhas[3][COLUNAS - 1] = '\0';
    CHECK(!tentar("\n", true, qtd, NULL), "linha curta");
    ler_base(); strcat(linhas[3], "#");
    CHECK(!tentar("\n", true, qtd, NULL), "linha longa");
    ler_base(); linhas[3][5] = '?';
    CHECK(!tentar("\n", true, qtd, NULL), "caractere fora da tabela");
    ler_base(); trocar('P', ' ');
    CHECK(!tentar("\n", true, qtd, NULL), "sem entregador");
    ler_base(); trocar('Z', ' ');
    CHECK(!tentar("\n", true, qtd, NULL), "sem zumbi");
    ler_base(); trocar('a', ' '); trocar('b', ' '); trocar('c', ' ');
    CHECK(!tentar("\n", true, qtd, NULL), "sem kits");

    Jogo j;
    jogo_inicializar(&j);
    CHECK(!mapa_carregar(&j, "nao_existe.txt"), "arquivo inexistente");

    remove(ARQ);
    return resultado();
}

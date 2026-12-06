#include <stdio.h>
#include <string.h>

#include "ranking.h"

void ranking_inicializar(Ranking *r)
{
    memset(r, 0, sizeof(Ranking));
}

int ranking_inserir(Ranking *r, const char *iniciais, int pontos)
{
    int pos = 0;
    while (pos < r->qtd && r->entradas[pos].pontos >= pontos) {
        pos++;
    }
    if (pos >= RANKING_MAX) {
        return 0;
    }

    int ultimo = (r->qtd < RANKING_MAX) ? r->qtd : RANKING_MAX - 1;
    for (int i = ultimo; i > pos; i--) {
        r->entradas[i] = r->entradas[i - 1];
    }

    snprintf(r->entradas[pos].iniciais, sizeof(r->entradas[pos].iniciais), "%s", iniciais);
    r->entradas[pos].pontos = pontos;
    if (r->qtd < RANKING_MAX) {
        r->qtd++;
    }
    return pos + 1;
}

bool ranking_carregar(Ranking *r, const char *caminho)
{
    ranking_inicializar(r);

    FILE *f = fopen(caminho, "r");
    if (f == NULL) {
        return false;
    }

    char ini[16];
    int pontos;
    while (fscanf(f, "%15s %d", ini, &pontos) == 2) {
        if (pontos >= 0) {
            ranking_inserir(r, ini, pontos);
        }
    }
    fclose(f);
    return true;
}

bool ranking_salvar(const Ranking *r, const char *caminho)
{
    FILE *f = fopen(caminho, "w");
    if (f == NULL) {
        return false;
    }

    bool ok = true;
    for (int i = 0; i < r->qtd; i++) {
        if (fprintf(f, "%s %d\n", r->entradas[i].iniciais, r->entradas[i].pontos) < 0) {
            ok = false;
        }
    }
    if (fclose(f) != 0) {
        ok = false;
    }
    return ok;
}
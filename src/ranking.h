#ifndef RANKING_H
#define RANKING_H

#include <stdbool.h>

#define RANKING_MAX      10
#define INICIAIS_MAX     3
#define RANKING_ARQUIVO  "ranking.txt"

typedef struct {
    char iniciais[INICIAIS_MAX + 1];
    int  pontos;
} EntradaRanking;

typedef struct {
    EntradaRanking entradas[RANKING_MAX];
    int            qtd;
} Ranking;

void ranking_inicializar(Ranking *r);
bool ranking_carregar(Ranking *r, const char *caminho);
bool ranking_salvar(const Ranking *r, const char *caminho);
int  ranking_inserir(Ranking *r, const char *iniciais, int pontos);

#endif
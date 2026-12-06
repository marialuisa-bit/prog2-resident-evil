#ifndef RANKING_TELA_H
#define RANKING_TELA_H

#include "ranking.h"

typedef struct {
    char texto[INICIAIS_MAX + 1];
    int  tamanho;
    int  colocacao;
} Iniciais;

typedef enum {
    INICIAIS_DIGITANDO,
    INICIAIS_CONFIRMADO,
    INICIAIS_PULADO
} ResultadoIniciais;

void iniciais_iniciar(Iniciais *in);
ResultadoIniciais iniciais_atualizar(Iniciais *in);
void iniciais_desenhar(const Iniciais *in, int pontos);
void ranking_desenhar(const Ranking *r, int destaque, int y);

bool leaderboard_atualizar(void);
void leaderboard_desenhar(const Ranking *r);

#endif
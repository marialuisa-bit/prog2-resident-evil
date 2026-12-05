// yago

#include <stddef.h>
#include <stdlib.h>

#include "zumbi.h"

static Pos proxima_posicao(Pos p, Direcao d)
{
    switch (d) {
        case DIR_CIMA:     return (Pos){p.linha - 1, p.coluna};
        case DIR_BAIXO:    return (Pos){p.linha + 1, p.coluna};
        case DIR_ESQUERDA: return (Pos){p.linha, p.coluna - 1};
        case DIR_DIREITA:  return (Pos){p.linha, p.coluna + 1};
        default:           return p;
    }
}

static Direcao direcao_oposta(Direcao d)
{
    switch (d) {
        case DIR_CIMA:     return DIR_BAIXO;
        case DIR_BAIXO:    return DIR_CIMA;
        case DIR_ESQUERDA: return DIR_DIREITA;
        case DIR_DIREITA:  return DIR_ESQUERDA;
        default:           return DIR_NENHUMA;
    }
}

/* Escolhe aleatoriamente uma direcao valida evitando a reversao imediata.
   So permite voltar pela oposta em beco sem saida; se cercado, retorna DIR_NENHUMA. */
static Direcao escolher_direcao(const Jogo *j, Pos pos, Direcao dir_atual)
{
    static const Direcao todas[4] = {
        DIR_CIMA, DIR_BAIXO, DIR_ESQUERDA, DIR_DIREITA
    };
    Direcao oposta = direcao_oposta(dir_atual);
    Direcao candidatas[4];
    int qtd = 0;

    for (int i = 0; i < 4; i++) {
        Direcao d = todas[i];
        if (d == oposta) {
            continue;
        }
        if (zumbi_celula_transitavel(j, proxima_posicao(pos, d))) {
            candidatas[qtd++] = d;
        }
    }

    if (qtd > 0) {
        return candidatas[rand() % qtd];
    }

    if (oposta != DIR_NENHUMA &&
        zumbi_celula_transitavel(j, proxima_posicao(pos, oposta))) {
        return oposta;
    }

    return DIR_NENHUMA;
}

static void zumbi_executar_passo(const Jogo *j, Zumbi *z)
{
    if (z->dir != DIR_NENHUMA) {
        Pos frente = proxima_posicao(z->pos, z->dir);
        if (zumbi_celula_transitavel(j, frente)) {
            z->pos = frente;
            return;
        }
    }

    Direcao nova = escolher_direcao(j, z->pos, z->dir);
    z->dir = nova;
    if (nova != DIR_NENHUMA) {
        z->pos = proxima_posicao(z->pos, nova);
    }
}

bool zumbi_celula_transitavel(const Jogo *j, Pos destino)
{
    if (j == NULL || j->mapa == NULL) {
        return false;
    }
    if (destino.linha < 0 || destino.linha >= LINHAS ||
        destino.coluna < 0 || destino.coluna >= COLUNAS) {
        return false;
    }

    Celula cel = j->mapa[destino.linha][destino.coluna];
    if (cel == CEL_PAREDE) {
        return false;
    }
    if (cel == CEL_PORTAO && j->relogio_portoes >= DURACAO_PORTAO) {
        return false;
    }

    return true;
}

void zumbis_inicializar(Jogo *j)
{
    if (j == NULL || j->zumbis == NULL || j->qtd_zumbis <= 0) {
        return;
    }

    for (int i = 0; i < j->qtd_zumbis; i++) {
        Zumbi *z = &j->zumbis[i];
        z->pos = z->pos_inicial;
        z->pos_anterior = z->pos_inicial;
        z->tempo_desde_passo = 0.0f;
        z->dir = escolher_direcao(j, z->pos, DIR_NENHUMA);
    }
}

void zumbis_atualizar(Jogo *j, float dt)
{
    if (j == NULL || !j->ativo || j->mapa == NULL ||
        j->zumbis == NULL || j->qtd_zumbis <= 0) {
        return;
    }

    for (int i = 0; i < j->qtd_zumbis; i++) {
        Zumbi *z = &j->zumbis[i];
        z->pos_anterior = z->pos;

        if (dt <= 0.0f) {
            continue;
        }

        z->tempo_desde_passo += dt;
        if (z->tempo_desde_passo >= INTERVALO_ZUMBI) {
            z->tempo_desde_passo -= INTERVALO_ZUMBI;
            if (z->tempo_desde_passo >= INTERVALO_ZUMBI) {
                z->tempo_desde_passo = 0.0f;
            }
            zumbi_executar_passo(j, z);
        }
    }
}

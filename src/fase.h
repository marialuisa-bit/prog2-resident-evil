// yago

#ifndef FASE_H
#define FASE_H

#include <stdbool.h>
#include "tipos.h"

/* Resultado dos eventos de cronometro, prioridade e conclusao de fase (T12).
   Serve para informar ao laco principal (main.c) o que aconteceu no frame,
   sem precisar alterar tipos.h nem save.h. */
typedef enum {
    EVENTO_NENHUM,          /* partida segue normalmente */
    EVENTO_TEMPO_ESGOTADO,  /* 1a prioridade: tempo chegou a zero (acionar T11 e encerrar frame) */
    EVENTO_COLISAO_ZUMBI,   /* 2a prioridade: contato com zumbi (acionar T11 e encerrar frame) */
    EVENTO_FASE_CONCLUIDA,  /* evacuou na saida S e carregou mapa(N+1).txt */
    EVENTO_VITORIA,         /* evacuou na saida S da ultima fase: venceu a partida! */
    EVENTO_ERRO_MAPA        /* falha ao abrir/ler o proximo mapa */
} EventoFase;

/* Retorna o tempo restante arredondado para cima em segundos inteiros (spec 2.13),
   limitado a zero (ex.: 0.2s -> 1, 0.0s -> 0). Usado pelo HUD (MM:SS). */
int fase_segundos_exibidos(const Jogo *j);

/* Conta quantos kits ainda nao foram entregues: no chao + na pilha (spec 2.5).
   Coletar um kit nao reduz esse total; apenas entregar reduz. */
int fase_kits_pendentes(const Jogo *j);

/* Retorna true somente quando nao resta nenhum kit no chao nem na pilha (spec 2.14). */
bool fase_saida_liberada(const Jogo *j);

/* Converte o tempo restante em pontos ao concluir a fase (spec 2.14, Tabela 3):
   1 ponto por segundo exibido restante (arredondado para cima com ceilf). */
int fase_pontos_por_tempo(float tempo_restante);

/* Desconta 'dt' do cronometro apenas se a partida estiver ativa (spec 2.13).
   Usa o float preciso para decidir o termino: retorna true se tempo_restante <= 0.0f. */
bool fase_atualizar_cronometro(Jogo *j, float dt);

/* Aplica a prioridade inicial de eventos na mesma atualizacao (spec 2.14):
   1o) Esgotamento do tempo -> retorna EVENTO_TEMPO_ESGOTADO (encerra atualizacao)
   2o) Contato com zumbi    -> retorna EVENTO_COLISAO_ZUMBI  (encerra atualizacao)
   Caso nenhum ocorra, retorna EVENTO_NENHUM (liberando 3o interacao e 4o evacuacao). */
EventoFase fase_prioridade_eventos(Jogo *j, float dt, bool houve_contato_zumbi);

/* 4a prioridade: se a saida estiver liberada, o entregador estiver sobre CEL_SAIDA
   e o tempo restante for positivo, soma os pontos do tempo restante e avanca para
   a proxima fase via jogo_proxima_fase(j) (ou declara vitoria na ultima fase). */
EventoFase fase_verificar_evacuacao(Jogo *j);

#endif

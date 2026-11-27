//malu

#ifndef JOGO_H
#define JOGO_H

#include "tipos.h"

typedef enum {
    FASE_OK,           /* fase carregada */
    FASE_SEM_ARQUIVO,  /* o arquivo mapaN.txt nao existe */
    FASE_ERRO          /* o arquivo existe, mas a leitura falhou */
} ResultadoFase;

/* Zera o Jogo (ponteiros NULL, ativo = false). Chamar uma vez ao abrir o programa. */
void jogo_inicializar(Jogo *j);

/* Alocacao do mapa LINHAS x COLUNAS (tudo CEL_LIVRE). Retorna NULL se faltar memoria. */
Celula **jogo_alocar_mapa(void);
void     jogo_liberar_mapa(Celula **mapa);

/* Libera mapa, kits e zumbis da fase atual (pode ser chamada varias vezes). */
void jogo_liberar_fase(Jogo *j);

/* Libera tudo e marca ativo = false. Chamar ao encerrar o programa. */
void jogo_destruir(Jogo *j);

/* Mostra uma mensagem no HUD por alguns segundos. */
void jogo_definir_mensagem(Jogo *j, const char *texto);

/* Carrega a fase 'numero' (arquivo mapa<numero>.txt) mantendo vidas e pontos.
   FASE_SEM_ARQUIVO: *j fica intacto.  FASE_ERRO: a fase e liberada e ativo = false. */
ResultadoFase jogo_carregar_fase(Jogo *j, int numero);

/* Menu "Novo Jogo": 3 vidas, 0 pontos, mapa1.txt. Se falhar, *j fica intacto. */
bool jogo_nova_partida(Jogo *j);

/* Passa para mapa(N+1).txt. FASE_SEM_ARQUIVO significa: a partida foi VENCIDA. */
ResultadoFase jogo_proxima_fase(Jogo *j);

#endif
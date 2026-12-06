//malu

#ifndef TIPOS_H
#define TIPOS_H

#include <stdbool.h>

/*constantes do jogo (spec 2.5)*/
#define LINHAS              20
#define COLUNAS             40
#define TAM_BLOCO           40
#define ALTURA_HUD          80
#define LARGURA_JANELA      (COLUNAS * TAM_BLOCO)               /* 1600 */
#define ALTURA_JANELA       (LINHAS * TAM_BLOCO + ALTURA_HUD)   /* 880  */

#define MAX_PILHA           3
#define MAX_ENTIDADES       (LINHAS * COLUNAS)  /* limite de sanidade p/ kits e zumbis */
#define VIDAS_INICIAIS      3
#define PONTOS_ENTREGA      100
#define PENALIDADE_COLISAO  50
#define DURACAO_PORTAO      4.0f    /* aberto 4 s, fechado 4 s */
#define INTERVALO_ZUMBI     0.5f    /* 2 blocos/s */
#define TEMPO_PRONTO        10.0f   /* "ja cumpriu qualquer intervalo": pode agir na hora */
#define MAX_MSG             64

/* posicao (spec 2.17: usada por entregador e zumbis)*/
typedef struct {
    int linha;
    int coluna;
} Pos;

/* terreno: so o que NAO se move e nao eh kit*/
typedef enum {
    CEL_LIVRE,
    CEL_PAREDE,
    CEL_ABRIGO_A,
    CEL_ABRIGO_B,
    CEL_ABRIGO_C,
    CEL_PORTAO,
    CEL_SAIDA
} Celula;

/*kits (spec 2.8)*/
typedef enum { KIT_A, KIT_B, KIT_C } TipoKit;
typedef enum { KIT_NO_CHAO, KIT_TRANSPORTADO, KIT_ENTREGUE } EstadoKit;

typedef struct {
    int       id;            /* igual ao indice no vetor de kits */
    TipoKit   tipo;
    Pos       pos_original;
    EstadoKit estado;
} Kit;

/* entregador (vulgo leon)*/
typedef struct {
    Pos   pos;
    Pos   pos_anterior;          /* para detectar troca de posicoes (spec 2.11) */
    Pos   pos_inicial;
    float tempo_desde_passo;     /* segundos desde o ultimo passo bem-sucedido */
    int   pilha[MAX_PILHA];      /* ids de kits; pilha[0] = base, pilha[qtd_pilha-1] = topo */
    int   qtd_pilha;
} Entregador;

/* Zumbis */
typedef enum { DIR_NENHUMA, DIR_CIMA, DIR_BAIXO, DIR_ESQUERDA, DIR_DIREITA } Direcao;

typedef struct {
    Pos     pos;
    Pos     pos_anterior;
    Pos     pos_inicial;
    Direcao dir;
    float   tempo_desde_passo;
} Zumbi;

/* Estado completo de uma partida */
typedef struct {
    bool  ativo;                 /* existe partida em memoria? (menu: Salvar/Voltar) */
    int   numero_fase;           /* 1, 2, 3... */
    int   vidas;
    int   pontos;
    int   pontos_entrada_fase;   /* pontuacao ao entrar na fase (spec 2.13) */

    float tempo_limite;          /* lido da 1a linha do mapa, em segundos */
    float tempo_restante;
    float relogio_portoes;       /* 0 .. 2*DURACAO_PORTAO; < DURACAO_PORTAO = abertos */

    /* mapa[linha][coluna]: LINHAS ponteiros, cada um para COLUNAS celulas.
       Alocacao: jogo_alocar_mapa(). Liberacao: jogo_liberar_mapa(). */
    Celula **mapa;

    Entregador entregador;

    Kit *kits;   int qtd_kits;       /* vetor alocado apos contar no mapa */
    Zumbi *zumbis; int qtd_zumbis;   /* idem */

    char  mensagem[MAX_MSG];     /* aviso para o HUD (sem acentos: fonte padrao da raylib) */
    float tempo_mensagem;        /* quanto tempo ainda mostrar a mensagem */

    /* extra opcional (spec secao 3): zumbis perseguem o entregador no mesmo corredor.
       Desligado por padrao; nao faz parte do save (eh uma opcao do menu) */
    bool  zumbis_inteligentes;

    /* opcao do menu: som mutado (sem efeitos nem musica). Nao faz parte do save */
    bool  som_mudo;
} Jogo;

#endif
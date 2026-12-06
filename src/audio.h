// miguel (audio: efeitos sonoros) - musicas por fase e sons de entrega, saida e vitoria

#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include "raylib.h"
#include "tipos.h"

/* Os sons do jogo. A variavel Audio fica dentro da main() (sem variaveis globais). */
typedef struct {
    Sound coleta;           /* quando o entregador pega um kit */
    Sound dano;             /* quando o entregador perde uma vida */
    Sound kit_entregue;     /* quando um kit eh entregue no abrigo */
    Sound saida_liberada;   /* quando a saida da fase eh liberada */
    Sound vitoria;          /* quando o jogador conclui o ultimo mapa */
    Music musica;           /* musica da fase atual (em loop) */
    int   fase_musica;      /* fase da musica carregada (0 = nenhuma tentativa ainda) */
    bool  musica_ok;        /* true se a musica da fase foi carregada */
    bool  musica_pausada;   /* true enquanto o menu ou outra tela esta aberta */
    bool  ok;               /* false se o audio nao abriu: o jogo segue sem som */
} Audio;

/* Abre o dispositivo de audio e carrega os sons (nomes e volumes no topo de audio.c).
   Chamar depois de InitWindow. Se algo falhar, o jogo continua sem esse som. */
void audio_iniciar(Audio *a);

/* Toca os sons conforme o que mudou no quadro: compara a pilha, as vidas e o estado da saida
   de ANTES de atualizar a partida com os de agora (so le o jogo). */
void audio_eventos(const Audio *a, int pilha_antes, int vidas_antes, bool saida_antes, const Jogo *j);

/* Toca o som de vitoria (chamar quando a partida for vencida). */
void audio_vitoria(const Audio *a);

/* Cuida da musica da fase. Chamar uma vez por quadro. 'em_jogo' eh true so na tela de jogo:
   fora dela (menu, ajuda, vitoria, derrota) a musica fica pausada ou para. A musica da fase N
   eh audio/mapaN musica.wav; se o arquivo nao existir, a fase fica sem musica. */
void audio_musica(Audio *a, const Jogo *j, bool em_jogo);

/* Aplica a opcao de som do menu (j->som_mudo): mutado = volume geral zero (efeitos e musica).
   Chamar uma vez por quadro. */
void audio_aplicar_mudo(const Audio *a, const Jogo *j);

/* Libera os sons e fecha o audio. Chamar antes de CloseWindow. */
void audio_encerrar(Audio *a);

#endif

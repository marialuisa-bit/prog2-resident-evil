// miguel (audio: efeitos sonoros)

#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include "raylib.h"
#include "tipos.h"

/* Os sons do jogo. A variavel Audio fica dentro da main() (sem variaveis globais). */
typedef struct {
    Sound coleta;   /* tocou quando o entregador pega um kit */
    Sound dano;     /* tocou quando o entregador perde uma vida */
    bool  ok;       /* false se o audio nao abriu: o jogo segue sem som */
} Audio;

/* Abre o dispositivo de audio e carrega os arquivos (nomes e volumes no topo de audio.c).
   Chamar depois de InitWindow. Se algo falhar, o jogo continua sem esse som. */
void audio_iniciar(Audio *a);

/* Toca os sons conforme o que mudou no quadro: compara a pilha e as vidas de ANTES de
   atualizar a partida com as de agora (so le o jogo). */
void audio_eventos(const Audio *a, int pilha_antes, int vidas_antes, const Jogo *j);

/* Libera os sons e fecha o audio. Chamar antes de CloseWindow. */
void audio_encerrar(Audio *a);

#endif

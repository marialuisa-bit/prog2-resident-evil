// miguel (audio: efeitos sonoros)

#include <string.h>

#include "audio.h"

/* ---- Para trocar um som: mude o nome do arquivo aqui (ou troque o arquivo na pasta audio/) ---- */
#define ARQ_COLETA     "audio/coleta.wav"
#define ARQ_DANO       "audio/dano.mp3"

/* ---- Para mudar o volume: 0.0 = mudo, 1.0 = normal ---- */
#define VOLUME_COLETA  0.8f
#define VOLUME_DANO    1.0f

void audio_iniciar(Audio *a)
{
    memset(a, 0, sizeof(*a));          /* sons zerados = "nao carregados" */

    InitAudioDevice();
    if (!IsAudioDeviceReady()) {
        return;                        /* sem placa de som: segue sem audio */
    }
    a->ok = true;

    a->coleta = LoadSound(ARQ_COLETA);
    a->dano = LoadSound(ARQ_DANO);
    SetSoundVolume(a->coleta, VOLUME_COLETA);
    SetSoundVolume(a->dano, VOLUME_DANO);
}

void audio_eventos(const Audio *a, int pilha_antes, int vidas_antes, const Jogo *j)
{
    if (!a->ok) {
        return;
    }
    if (j->entregador.qtd_pilha > pilha_antes && IsSoundValid(a->coleta)) {
        PlaySound(a->coleta);
    }
    if (j->vidas < vidas_antes && IsSoundValid(a->dano)) {
        PlaySound(a->dano);
    }
}

void audio_encerrar(Audio *a)
{
    if (!a->ok) {
        return;
    }
    if (IsSoundValid(a->coleta)) {
        UnloadSound(a->coleta);
    }
    if (IsSoundValid(a->dano)) {
        UnloadSound(a->dano);
    }
    CloseAudioDevice();
    a->ok = false;
}

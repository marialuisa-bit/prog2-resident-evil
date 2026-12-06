// miguel (audio: efeitos sonoros) - musicas por fase e sons de entrega, saida e vitoria

#include <stdio.h>
#include <string.h>

#include "audio.h"
#include "fase.h"

/* ---- Para trocar um som: mude o nome do arquivo aqui (ou troque o arquivo na pasta audio/) ---- */
#define ARQ_COLETA          "audio/coleta.wav"
#define ARQ_DANO            "audio/dano.mp3"
#define ARQ_KIT_ENTREGUE    "audio/kit entregue.wav"
#define ARQ_SAIDA_LIBERADA  "audio/saida liberada.mp3"
#define ARQ_VITORIA         "audio/vitoria.wav"
/* musica da fase N: audio/mapaN musica.wav (qualquer quantidade de fases) */
#define FORMATO_MUSICA      "audio/mapa%d musica.wav"

/* ---- Para mudar o volume: 0.0 = mudo, 1.0 = normal ---- */
#define VOLUME_COLETA          0.8f
#define VOLUME_DANO            1.0f
#define VOLUME_KIT_ENTREGUE    0.9f
#define VOLUME_SAIDA_LIBERADA  0.9f
#define VOLUME_VITORIA         1.0f
#define VOLUME_MUSICA          0.4f     /* mais baixa para nao cobrir os efeitos */

/* carrega um som e ajusta o volume; sem o arquivo, o Sound fica "nao carregado" */
static Sound carregar_som(const char *arquivo, float volume)
{
    Sound s = LoadSound(arquivo);
    if (IsSoundValid(s)) {
        SetSoundVolume(s, volume);
    }
    return s;
}

static void tocar(const Sound *s)
{
    if (IsSoundValid(*s)) {
        PlaySound(*s);
    }
}

static void descarregar_som(Sound *s)
{
    if (IsSoundValid(*s)) {
        UnloadSound(*s);
    }
}

static void descarregar_musica(Audio *a)
{
    if (a->musica_ok) {
        StopMusicStream(a->musica);
        UnloadMusicStream(a->musica);
    }
    a->musica_ok = false;
    a->musica_pausada = false;
}

void audio_iniciar(Audio *a)
{
    memset(a, 0, sizeof(*a));          /* sons zerados = "nao carregados" */

    InitAudioDevice();
    if (!IsAudioDeviceReady()) {
        return;                        /* sem placa de som: segue sem audio */
    }
    a->ok = true;

    a->coleta = carregar_som(ARQ_COLETA, VOLUME_COLETA);
    a->dano = carregar_som(ARQ_DANO, VOLUME_DANO);
    a->kit_entregue = carregar_som(ARQ_KIT_ENTREGUE, VOLUME_KIT_ENTREGUE);
    a->saida_liberada = carregar_som(ARQ_SAIDA_LIBERADA, VOLUME_SAIDA_LIBERADA);
    a->vitoria = carregar_som(ARQ_VITORIA, VOLUME_VITORIA);
}

void audio_eventos(const Audio *a, int pilha_antes, int vidas_antes, bool saida_antes, const Jogo *j)
{
    if (!a->ok) {
        return;
    }
    if (j->entregador.qtd_pilha > pilha_antes) {
        tocar(&a->coleta);
    }
    if (j->vidas < vidas_antes) {
        tocar(&a->dano);
    } else if (j->entregador.qtd_pilha < pilha_antes) {
        tocar(&a->kit_entregue);        /* a pilha diminuiu sem perder vida: foi uma entrega */
    }
    if (j->ativo && !saida_antes && fase_saida_liberada(j)) {
        tocar(&a->saida_liberada);
    }
}

void audio_vitoria(const Audio *a)
{
    if (a->ok) {
        tocar(&a->vitoria);
    }
}

void audio_musica(Audio *a, const Jogo *j, bool em_jogo)
{
    if (!a->ok) {
        return;
    }

    if (!em_jogo) {
        if (!j->ativo) {
            descarregar_musica(a);          /* vitoria ou derrota: a fase acabou */
            a->fase_musica = 0;
        } else if (a->musica_ok && !a->musica_pausada) {
            PauseMusicStream(a->musica);    /* menu ou ajuda: a musica espera */
            a->musica_pausada = true;
        }
        return;
    }

    if (a->fase_musica != j->numero_fase) {
        char arquivo[64];
        descarregar_musica(a);
        a->fase_musica = j->numero_fase;    /* marca antes: sem arquivo, nao tenta todo quadro */
        snprintf(arquivo, sizeof(arquivo), FORMATO_MUSICA, j->numero_fase);
        a->musica = LoadMusicStream(arquivo);
        if (IsMusicValid(a->musica)) {
            a->musica.looping = true;       /* repete ate a fase acabar */
            SetMusicVolume(a->musica, VOLUME_MUSICA);
            PlayMusicStream(a->musica);
            a->musica_ok = true;
        }
    }

    if (a->musica_ok) {
        if (a->musica_pausada) {
            ResumeMusicStream(a->musica);
            a->musica_pausada = false;
        }
        UpdateMusicStream(a->musica);
    }
}

void audio_aplicar_mudo(const Audio *a, const Jogo *j)
{
    if (a->ok) {
        SetMasterVolume(j->som_mudo ? 0.0f : 1.0f);
    }
}

void audio_encerrar(Audio *a)
{
    if (!a->ok) {
        return;
    }
    descarregar_musica(a);
    descarregar_som(&a->coleta);
    descarregar_som(&a->dano);
    descarregar_som(&a->kit_entregue);
    descarregar_som(&a->saida_liberada);
    descarregar_som(&a->vitoria);
    CloseAudioDevice();
    a->ok = false;
}

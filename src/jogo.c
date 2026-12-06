//malu

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "jogo.h"
#include "mapa.h"
#include "zumbi.h"

void jogo_inicializar(Jogo *j)
{
    memset(j, 0, sizeof(Jogo));
    j->mapa = NULL;
    j->kits = NULL;
    j->zumbis = NULL;
}

void jogo_liberar_mapa(Celula **mapa)
{
    if (mapa == NULL) {
        return;
    }
    for (int i = 0; i < LINHAS; i++) {
        free(mapa[i]);          /* free(NULL) e permitido */
    }
    free(mapa);
}

Celula **jogo_alocar_mapa(void)
{
    Celula **mapa = calloc(LINHAS, sizeof(Celula *));
    if (mapa == NULL) {
        return NULL;
    }
    for (int i = 0; i < LINHAS; i++) {
        mapa[i] = calloc(COLUNAS, sizeof(Celula));   /* calloc: tudo CEL_LIVRE */
        if (mapa[i] == NULL) {
            jogo_liberar_mapa(mapa);
            return NULL;
        }
    }
    return mapa;
}

void jogo_liberar_fase(Jogo *j)
{
    jogo_liberar_mapa(j->mapa);
    j->mapa = NULL;

    free(j->kits);
    j->kits = NULL;
    j->qtd_kits = 0;

    free(j->zumbis);
    j->zumbis = NULL;
    j->qtd_zumbis = 0;
}

void jogo_destruir(Jogo *j)
{
    jogo_liberar_fase(j);
    j->ativo = false;
}

void jogo_definir_mensagem(Jogo *j, const char *texto)
{
    snprintf(j->mensagem, MAX_MSG, "%s", texto);
    j->tempo_mensagem = 3.0f;
}

ResultadoFase jogo_carregar_fase(Jogo *j, int numero)
{
    char caminho[64];
    snprintf(caminho, sizeof(caminho), "mapa%d.txt", numero);

    /* O arquivo nao existe? Entao nao ha fase: *j fica intacto. */
    FILE *teste = fopen(caminho, "r");
    if (teste == NULL) {
        return FASE_SEM_ARQUIVO;
    }
    fclose(teste);

    /* Libera a fase anterior ANTES de carregar a nova (sem vazamento). */
    jogo_liberar_fase(j);

    if (!mapa_carregar(j, caminho)) {
        jogo_liberar_fase(j);       /* garantia extra */
        j->ativo = false;
        jogo_definir_mensagem(j, "Erro ao ler o mapa");
        return FASE_ERRO;
    }

    /* Preserva vidas e pontos; reinicia o resto (spec 2.14). */
    j->numero_fase = numero;
    j->pontos_entrada_fase = j->pontos;
    j->tempo_restante = j->tempo_limite;
    j->relogio_portoes = 0.0f;

    j->entregador.pos_anterior = j->entregador.pos;
    j->entregador.qtd_pilha = 0;
    j->entregador.tempo_desde_passo = TEMPO_PRONTO;

    zumbis_inicializar(j);

    j->mensagem[0] = '\0';
    j->tempo_mensagem = 0.0f;
    j->ativo = true;
    return FASE_OK;
}

bool jogo_nova_partida(Jogo *j)
{
    /* Monta a partida nova num Jogo temporario: se falhar, a atual nao e perdida. */
    Jogo novo;
    jogo_inicializar(&novo);
    novo.vidas = VIDAS_INICIAIS;
    novo.pontos = 0;

    ResultadoFase r = jogo_carregar_fase(&novo, 1);
    if (r != FASE_OK) {
        jogo_definir_mensagem(j, r == FASE_SEM_ARQUIVO ? "mapa1.txt nao encontrado"
                                                       : "Erro ao ler mapa1.txt");
        fprintf(stderr, "Nao foi possivel iniciar a partida (mapa1.txt).\n");
        return false;
    }

    novo.zumbis_inteligentes = j->zumbis_inteligentes;   /* opcao do menu: continua valendo */
    novo.som_mudo = j->som_mudo;
    jogo_destruir(j);   /* libera a partida antiga */
    *j = novo;          /* 'novo' nao e mais usado: os ponteiros agora pertencem a *j */
    return true;
}

ResultadoFase jogo_proxima_fase(Jogo *j)
{
    return jogo_carregar_fase(j, j->numero_fase + 1);
}
// yago

#include <math.h>
#include <stddef.h>

#include "fase.h"
#include "jogo.h"
#include "zumbi.h"

/* Helper interno: garante que linha e coluna estao dentro da matriz do mapa
   antes de indexar j->mapa (spec 2.17: nao usar posicoes fora dos limites). */
static bool posicao_dentro_limites(Pos p)
{
    return p.linha >= 0 && p.linha < LINHAS &&
           p.coluna >= 0 && p.coluna < COLUNAS;
}

/* Helper interno: reposiciona o entregador na posicao inicial da fase com a
   pilha vazia e pronto para agir imediatamente (spec 2.12 e 2.13). */
static void reposicionar_entregador_sem_carga(Jogo *j)
{
    j->entregador.pos = j->entregador.pos_inicial;
    j->entregador.pos_anterior = j->entregador.pos_inicial;
    j->entregador.tempo_desde_passo = TEMPO_PRONTO;
    j->entregador.qtd_pilha = 0;
    for (int i = 0; i < MAX_PILHA; i++) {
        j->entregador.pilha[i] = 0;
    }
}

int fase_segundos_exibidos(const Jogo *j)
{
    if (j == NULL || j->tempo_restante <= 0.0f) {
        return 0;
    }
    return (int)ceilf(j->tempo_restante);
}

int fase_kits_pendentes(const Jogo *j)
{
    if (j == NULL || j->kits == NULL || j->qtd_kits <= 0) {
        return 0;
    }

    int pendentes = 0;
    for (int i = 0; i < j->qtd_kits; i++) {
        if (j->kits[i].estado != KIT_ENTREGUE) {
            pendentes++;
        }
    }
    return pendentes;
}

bool fase_saida_liberada(const Jogo *j)
{
    if (j == NULL || j->kits == NULL || j->qtd_kits <= 0) {
        return false;
    }
    return fase_kits_pendentes(j) == 0 && j->entregador.qtd_pilha == 0;
}

int fase_pontos_por_tempo(float tempo_restante)
{
    if (tempo_restante <= 0.0f) {
        return 0;
    }
    return (int)ceilf(tempo_restante);
}

bool fase_atualizar_cronometro(Jogo *j, float dt)
{
    if (j == NULL || !j->ativo) {
        return false;
    }

    if (dt > 0.0f) {
        j->tempo_restante -= dt;
    }

    if (j->tempo_restante <= 0.0f) {
        j->tempo_restante = 0.0f;
        return true;
    }
    return false;
}

EventoFase fase_prioridade_eventos(Jogo *j, float dt, bool houve_contato_zumbi)
{
    if (j == NULL || !j->ativo) {
        return EVENTO_NENHUM;
    }

    /* 1a prioridade: esgotamento do tempo (spec 2.14).
       Se o tempo zerou, encerra a atualizacao deste frame imediatamente. */
    if (fase_atualizar_cronometro(j, dt)) {
        return EVENTO_TEMPO_ESGOTADO;
    }

    /* 2a prioridade: contato com zumbi (spec 2.11 e 2.14).
       Se houve contato, encerra a atualizacao antes de interacao e evacuacao. */
    if (houve_contato_zumbi) {
        return EVENTO_COLISAO_ZUMBI;
    }

    return EVENTO_NENHUM;
}

EventoFase fase_verificar_evacuacao(Jogo *j)
{
    if (j == NULL || !j->ativo || j->mapa == NULL) {
        return EVENTO_NENHUM;
    }

    if (j->tempo_restante <= 0.0f || !fase_saida_liberada(j)) {
        return EVENTO_NENHUM;
    }

    Pos p = j->entregador.pos;
    if (!posicao_dentro_limites(p) || j->mapa[p.linha][p.coluna] != CEL_SAIDA) {
        return EVENTO_NENHUM;
    }

    int bonus = fase_pontos_por_tempo(j->tempo_restante);
    j->pontos += bonus;

    ResultadoFase r = jogo_proxima_fase(j);
    if (r == FASE_OK) {
        jogo_definir_mensagem(j, "Fase concluida!");
        return EVENTO_FASE_CONCLUIDA;
    }
    if (r == FASE_SEM_ARQUIVO) {
        j->ativo = false;
        jogo_definir_mensagem(j, "Vitoria! Todos os mapas concluidos");
        return EVENTO_VITORIA;
    }

    j->pontos -= bonus;
    return EVENTO_ERRO_MAPA;
}

bool fase_aplicar_colisao(Jogo *j)
{
    if (j == NULL || !j->ativo) {
        return false;
    }

    j->vidas--;
    j->pontos -= PENALIDADE_COLISAO;
    if (j->pontos < 0) {
        j->pontos = 0;
    }

    if (j->vidas <= 0) {
        j->vidas = 0;
        j->ativo = false;
        jogo_definir_mensagem(j, "Derrota! Sem vidas apos colisao com zumbi");
        return false;
    }

    /* Devolve apenas os kits transportados as suas posicoes originais,
       preservando entregas concluidas e os demais kits no chao (spec 2.12). */
    if (j->kits != NULL) {
        for (int i = 0; i < j->entregador.qtd_pilha && i < MAX_PILHA; i++) {
            int id = j->entregador.pilha[i];
            if (id >= 0 && id < j->qtd_kits && j->kits[id].estado != KIT_ENTREGUE) {
                j->kits[id].estado = KIT_NO_CHAO;
            }
        }
        for (int i = 0; i < j->qtd_kits; i++) {
            if (j->kits[i].estado == KIT_TRANSPORTADO) {
                j->kits[i].estado = KIT_NO_CHAO;
            }
        }
    }

    reposicionar_entregador_sem_carga(j);
    zumbis_inicializar(j);
    jogo_definir_mensagem(j, "Colisao com zumbi! -1 vida, -50 pontos");
    return true;
}

bool fase_reiniciar_por_tempo(Jogo *j)
{
    if (j == NULL || !j->ativo) {
        return false;
    }

    j->vidas--;
    /* Restaura pontuacao de entrada sem aplicar penalidade de 50 pontos (spec 2.13). */
    j->pontos = j->pontos_entrada_fase;

    if (j->vidas <= 0) {
        j->vidas = 0;
        j->tempo_restante = 0.0f;
        j->ativo = false;
        jogo_definir_mensagem(j, "Derrota! Tempo esgotado e sem vidas");
        return false;
    }

    if (j->kits != NULL) {
        for (int i = 0; i < j->qtd_kits; i++) {
            j->kits[i].estado = KIT_NO_CHAO;
        }
    }

    /* Reinicia o ciclo dos portoes ANTES de zumbis_inicializar() para que
       zumbis adjacentes a portoes enxerguem o portao aberto ao sortear direcao. */
    j->relogio_portoes = 0.0f;
    j->tempo_restante = j->tempo_limite;
    reposicionar_entregador_sem_carga(j);
    zumbis_inicializar(j);
    jogo_definir_mensagem(j, "Tempo esgotado! -1 vida, fase reiniciada");
    return true;
}

EventoFase fase_resolver_eventos_iniciais(Jogo *j, float dt, bool houve_contato_zumbi)
{
    EventoFase ev = fase_prioridade_eventos(j, dt, houve_contato_zumbi);
    if (ev == EVENTO_TEMPO_ESGOTADO) {
        return fase_reiniciar_por_tempo(j) ? EVENTO_TEMPO_ESGOTADO : EVENTO_DERROTA;
    }
    if (ev == EVENTO_COLISAO_ZUMBI) {
        return fase_aplicar_colisao(j) ? EVENTO_COLISAO_ZUMBI : EVENTO_DERROTA;
    }
    return ev;
}

// yago
/* Testes da T12: cronometro, liberacao da saida, conclusao da fase,
   tempo restante virando pontos e prioridade de eventos.
   Rodar na raiz do projeto (onde estao mapa1.txt, mapa2.txt...): make teste */

#include <stdio.h>
#include <stdbool.h>

#include "jogo.h"
#include "fase.h"

static int falhas = 0;

#define CHECK(cond, texto)                                         \
    do {                                                           \
        if (cond) { printf("  [OK]    %s\n", texto); }             \
        else      { printf("  [FALHA] %s\n", texto); falhas++; }   \
    } while (0)

/* Acha onde fica a celula CEL_SAIDA ('S') no mapa carregado. */
static Pos encontrar_saida(const Jogo *j)
{
    for (int l = 0; l < LINHAS; l++) {
        for (int c = 0; c < COLUNAS; c++) {
            if (j->mapa[l][c] == CEL_SAIDA) {
                return (Pos){l, c};
            }
        }
    }
    return (Pos){0, 0};
}

/* Marca todos os kits da fase como entregues e esvazia a pilha. */
static void entregar_todos_os_kits(Jogo *j)
{
    for (int i = 0; i < j->qtd_kits; i++) {
        j->kits[i].estado = KIT_ENTREGUE;
    }
    j->entregador.qtd_pilha = 0;
}

/* Simula a ordem completa de eventos de um frame (spec 2.14):
   1o tempo esgotado -> 2o contato com zumbi -> 3o interacao -> 4o evacuacao. */
static EventoFase simular_frame(Jogo *j, float dt, bool houve_contato_zumbi,
                                bool apertou_espaco, bool *interacao_executada)
{
    *interacao_executada = false;

    EventoFase ev = fase_prioridade_eventos(j, dt, houve_contato_zumbi);
    if (ev != EVENTO_NENHUM) {
        return ev; /* curto-circuito: encerra atualizacao no 1o ou 2o evento */
    }

    if (apertou_espaco) {
        *interacao_executada = true; /* 3o: interacao kit/abrigo permitida */
    }

    return fase_verificar_evacuacao(j); /* 4o: evacuacao na saida S */
}

int main(void)
{
    Jogo j;
    jogo_inicializar(&j);

    printf("1) Segundos exibidos e conversao de tempo em pontos (ceilf)\n");
    CHECK(jogo_nova_partida(&j), "nova partida carregada");
    j.tempo_restante = 240.0f;
    CHECK(fase_segundos_exibidos(&j) == 240, "240.0s exibe 240s");
    CHECK(fase_pontos_por_tempo(240.0f) == 240, "240.0s vale 240 pontos");

    j.tempo_restante = 45.2f;
    CHECK(fase_segundos_exibidos(&j) == 46, "45.2s arredonda para cima -> 46s");
    CHECK(fase_pontos_por_tempo(45.2f) == 46, "45.2s vale 46 pontos");

    j.tempo_restante = 0.01f;
    CHECK(fase_segundos_exibidos(&j) == 1, "0.01s ainda exibe 1s no HUD");

    j.tempo_restante = 0.0f;
    CHECK(fase_segundos_exibidos(&j) == 0 && fase_pontos_por_tempo(0.0f) == 0,
          "0.0s exibe 0s e vale 0 pontos");
    CHECK(fase_pontos_por_tempo(-2.0f) == 0, "tempo negativo limitado a 0 pontos");

    printf("2) Kits pendentes e liberacao da saida\n");
    int total_inicial = j.qtd_kits;
    CHECK(fase_kits_pendentes(&j) == total_inicial, "inicio: todos os kits pendentes");
    CHECK(!fase_saida_liberada(&j), "inicio: saida bloqueada");

    /* Coletar um kit muda estado p/ KIT_TRANSPORTADO, mas NAO reduz pendentes */
    j.kits[0].estado = KIT_TRANSPORTADO;
    j.entregador.pilha[0] = 0;
    j.entregador.qtd_pilha = 1;
    CHECK(fase_kits_pendentes(&j) == total_inicial,
          "coletar kit nao reduz o total de pendentes");
    CHECK(!fase_saida_liberada(&j), "com kit na pilha: saida bloqueada");

    /* Entregar todos menos o ultimo */
    for (int i = 0; i < j.qtd_kits - 1; i++) {
        j.kits[i].estado = KIT_ENTREGUE;
    }
    j.entregador.qtd_pilha = 0;
    CHECK(fase_kits_pendentes(&j) == 1 && !fase_saida_liberada(&j),
          "faltando 1 kit no chao: saida ainda bloqueada");

    /* Entregar o ultimo kit */
    j.kits[j.qtd_kits - 1].estado = KIT_ENTREGUE;
    CHECK(fase_kits_pendentes(&j) == 0 && fase_saida_liberada(&j),
          "todos entregues e pilha vazia: saida liberada!");

    printf("3) Cronometro ativo vs pausado e valor preciso\n");
    j.ativo = false;
    j.tempo_restante = 10.0f;
    CHECK(!fase_atualizar_cronometro(&j, 3.0f) && j.tempo_restante == 10.0f,
          "partida inativa nao desconta tempo");

    j.ativo = true;
    j.tempo_restante = 1.0f;
    CHECK(!fase_atualizar_cronometro(&j, 0.6f), "restam 0.4s: ainda nao esgotou");
    CHECK(fase_segundos_exibidos(&j) == 1, "restam 0.4s: HUD mostra 1s");
    CHECK(fase_atualizar_cronometro(&j, 0.5f), "descontar 0.5s esgota o tempo");
    CHECK(j.tempo_restante == 0.0f, "tempo travado em 0.0f ao esgotar");

    printf("4) Evacuacao, bonus de tempo e progressao ate a vitoria\n");
    CHECK(jogo_nova_partida(&j), "reinicia partida limpa na fase 1");
    Pos saida = encontrar_saida(&j);
    j.entregador.pos = saida;
    CHECK(fase_verificar_evacuacao(&j) == EVENTO_NENHUM && j.numero_fase == 1,
          "pisar na saida antes de entregar todos os kits nao encerra a fase");

    entregar_todos_os_kits(&j);
    j.entregador.pos = j.entregador.pos_inicial;
    CHECK(fase_verificar_evacuacao(&j) == EVENTO_NENHUM,
          "saida liberada mas entregador longe do S nao encerra a fase");

    j.pontos = 600;
    j.tempo_restante = 45.2f; /* deve virar +46 pontos */
    j.entregador.pos = saida;
    CHECK(fase_verificar_evacuacao(&j) == EVENTO_FASE_CONCLUIDA,
          "pisar no S com saida liberada conclui a fase 1");
    CHECK(j.numero_fase == 2 && j.ativo, "avancou para a fase 2 e segue ativo");
    CHECK(j.pontos == 646, "somou 46 pontos do tempo restante (600 + 46)");
    CHECK(j.pontos_entrada_fase == 646, "fase 2 registrou 646 como pontuacao de entrada");

    /* Avanca pelas demais fases ate vencer a ultima */
    EventoFase ev_final = EVENTO_NENHUM;
    while (j.ativo) {
        entregar_todos_os_kits(&j);
        j.tempo_restante = 10.0f;
        j.entregador.pos = encontrar_saida(&j);
        ev_final = fase_verificar_evacuacao(&j);
        if (ev_final != EVENTO_FASE_CONCLUIDA) {
            break;
        }
    }
    CHECK(ev_final == EVENTO_VITORIA, "concluir a ultima fase retorna EVENTO_VITORIA");
    CHECK(!j.ativo, "apos a vitoria a partida fica inativa (ativo = false)");

    printf("5) Prioridade de eventos na mesma atualizacao\n");
    CHECK(jogo_nova_partida(&j), "nova partida para testar prioridades");
    entregar_todos_os_kits(&j);
    j.entregador.pos = encontrar_saida(&j);
    bool interagiu = false;

    /* Conflito A: tempo esgota + zumbi encosta + sobre saida S liberada */
    j.tempo_restante = 0.1f;
    EventoFase ev = simular_frame(&j, 0.2f, true, true, &interagiu);
    CHECK(ev == EVENTO_TEMPO_ESGOTADO && !interagiu && j.numero_fase == 1,
          "1o tempo esgotado vence zumbi, interacao e evacuacao");

    /* Conflito B: tempo positivo + zumbi encosta + sobre saida S liberada */
    j.tempo_restante = 30.0f;
    ev = simular_frame(&j, 0.1f, true, true, &interagiu);
    CHECK(ev == EVENTO_COLISAO_ZUMBI && !interagiu && j.numero_fase == 1,
          "2o contato com zumbi bloqueia interacao e evacuacao");

    /* Caso C: tempo positivo + sem zumbi -> permite interacao (3o) e evacua (4o) */
    ev = simular_frame(&j, 0.1f, false, true, &interagiu);
    CHECK(interagiu && ev == EVENTO_FASE_CONCLUIDA && j.numero_fase == 2,
          "sem tempo zerado nem zumbi: executa 3o interacao e 4o evacuacao");

    printf("6) Seguranca com ponteiros NULL e liberacao de memoria\n");
    CHECK(fase_segundos_exibidos(NULL) == 0 && fase_kits_pendentes(NULL) == 0 &&
          !fase_saida_liberada(NULL) && !fase_atualizar_cronometro(NULL, 1.0f) &&
          fase_prioridade_eventos(NULL, 1.0f, true) == EVENTO_NENHUM &&
          fase_verificar_evacuacao(NULL) == EVENTO_NENHUM,
          "funcoes tratam ponteiro NULL com seguranca");

    jogo_destruir(&j);
    CHECK(j.mapa == NULL && j.kits == NULL && j.zumbis == NULL, "memoria liberada");

    printf("\n%s (%d falha(s))\n", falhas == 0 ? "TODOS OS TESTES DA T12 PASSARAM" : "HA FALHAS", falhas);
    return falhas == 0 ? 0 : 1;
}

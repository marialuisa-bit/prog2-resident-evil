// yago
/* Testes da T11 e T12: cronometro, liberacao da saida, conclusao da fase,
   prioridade de eventos, colisao com zumbi e reinicio por falta de tempo.
   Rodar na raiz do projeto (onde estao mapa1.txt, mapa2.txt...): make teste */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "jogo.h"
#include "fase.h"
#include "zumbi.h"

static int falhas = 0;

#define CHECK(cond, texto)                                         \
    do {                                                           \
        if (cond) { printf("  [OK]    %s\n", texto); }             \
        else      { printf("  [FALHA] %s\n", texto); falhas++; }   \
    } while (0)

static bool pos_igual(Pos a, Pos b)
{
    return a.linha == b.linha && a.coluna == b.coluna;
}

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
    srand(42);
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

    printf("7) Colisao com zumbi (spec 2.12)\n");
    CHECK(jogo_nova_partida(&j), "nova partida para testar colisao");
    j.vidas = 3;
    j.pontos = 30;
    j.pontos_entrada_fase = 0;
    j.tempo_restante = 123.5f;
    j.relogio_portoes = 5.5f;

    /* Move entregador e zumbis, entrega kit 0, transporta kits 1 e 2 */
    j.entregador.pos = (Pos){10, 10};
    j.entregador.pos_anterior = (Pos){10, 9};
    j.entregador.tempo_desde_passo = 0.0f;
    j.kits[0].estado = KIT_ENTREGUE;
    j.kits[1].estado = KIT_TRANSPORTADO;
    j.kits[2].estado = KIT_TRANSPORTADO;
    j.entregador.pilha[0] = 1;
    j.entregador.pilha[1] = 2;
    j.entregador.qtd_pilha = 2;

    Pos orig_kit1 = j.kits[1].pos_original;
    Pos orig_kit2 = j.kits[2].pos_original;
    Pos z_antes = j.zumbis[0].pos;
    j.zumbis[0].pos = (Pos){10, 11};
    j.zumbis[0].pos_anterior = z_antes;
    j.zumbis[0].tempo_desde_passo = 0.4f;

    CHECK(fase_aplicar_colisao(&j), "colisao com vidas > 1 mantem partida ativa");
    CHECK(j.vidas == 2, "colisao desconta 1 vida (3 -> 2)");
    CHECK(j.pontos == 0, "penalidade de 50 pontos truncada em 0 (30 -> 0)");
    CHECK(pos_igual(j.entregador.pos, j.entregador.pos_inicial) &&
          pos_igual(j.entregador.pos_anterior, j.entregador.pos_inicial) &&
          j.entregador.tempo_desde_passo == TEMPO_PRONTO &&
          j.entregador.qtd_pilha == 0,
          "entregador volta para pos_inicial com pilha vazia e pode agir na hora");
    CHECK(j.kits[0].estado == KIT_ENTREGUE,
          "kit ja entregue permanece KIT_ENTREGUE apos colisao");
    CHECK(j.kits[1].estado == KIT_NO_CHAO && pos_igual(j.kits[1].pos_original, orig_kit1) &&
          j.kits[2].estado == KIT_NO_CHAO && pos_igual(j.kits[2].pos_original, orig_kit2),
          "apenas kits transportados voltam ao chao nas posicoes originais");
    if (j.qtd_kits > 3) {
        CHECK(j.kits[3].estado == KIT_NO_CHAO, "demais kits no chao permanecem no chao");
    }
    CHECK(j.tempo_restante == 123.5f && j.relogio_portoes == 5.5f &&
          j.pontos_entrada_fase == 0,
          "tempo restante, relogio dos portoes e pontos de entrada sao preservados");
    CHECK(pos_igual(j.zumbis[0].pos, j.zumbis[0].pos_inicial) &&
          pos_igual(j.zumbis[0].pos_anterior, j.zumbis[0].pos_inicial) &&
          j.zumbis[0].tempo_desde_passo == 0.0f,
          "zumbis retornam a pos_inicial e aguardam 0,5 s para o proximo passo");

    /* Segunda colisao com pontos >= 50, pontos == 0 e saida liberada */
    j.pontos = 180;
    CHECK(fase_aplicar_colisao(&j) && j.vidas == 1 && j.pontos == 130,
          "colisao com 180 pontos reduz para 130 (2 -> 1 vida)");

    j.vidas = 2;
    j.pontos = 0;
    CHECK(fase_aplicar_colisao(&j) && j.pontos == 0,
          "colisao com 0 pontos mantem 0 pontos");

    entregar_todos_os_kits(&j);
    j.vidas = 2;
    CHECK(fase_aplicar_colisao(&j) && fase_saida_liberada(&j),
          "se todos os kits ja estavam entregues, saida segue liberada apos colisao");

    /* Coexistencia: zumbi reinicia sobre kit devolvido na mesma celula */
    j.vidas = 2;
    j.zumbis[0].pos_inicial = j.kits[0].pos_original;
    j.zumbis[0].pos = (Pos){1, 1};
    j.kits[0].estado = KIT_TRANSPORTADO;
    j.entregador.pilha[0] = 0;
    j.entregador.qtd_pilha = 1;
    CHECK(fase_aplicar_colisao(&j) &&
          pos_igual(j.zumbis[0].pos, j.kits[0].pos_original) &&
          j.kits[0].estado == KIT_NO_CHAO,
          "zumbi reiniciado sobre kit devolvido coexiste como entidade distinta");

    printf("8) Reinicio por falta de tempo (spec 2.13)\n");
    CHECK(jogo_nova_partida(&j), "nova partida para testar reinicio por tempo");
    j.vidas = 2; /* simula 1 vida ja perdida anteriormente */
    j.pontos_entrada_fase = 40;
    j.pontos = 340; /* ganhou 300 pontos na fase antes do tempo acabar */
    j.tempo_restante = 0.0f;
    j.relogio_portoes = 6.0f; /* portoes fechados antes do reinicio */
    j.entregador.pos = (Pos){12, 12};
    j.entregador.tempo_desde_passo = 0.1f;

    /* Entrega quase todos e deixa 1 na pilha */
    for (int i = 0; i < j.qtd_kits - 1; i++) {
        j.kits[i].estado = KIT_ENTREGUE;
    }
    j.kits[j.qtd_kits - 1].estado = KIT_TRANSPORTADO;
    j.entregador.pilha[0] = j.qtd_kits - 1;
    j.entregador.qtd_pilha = 1;

    /* Zumbi cercado por 3 paredes e 1 portao: com portao fechado fica DIR_NENHUMA;
       como reinicio abre portoes ANTES de zumbis_inicializar(), deve escolher o portao! */
    j.zumbis[0].pos_inicial = (Pos){10, 10};
    j.zumbis[0].pos = (Pos){10, 12};
    j.mapa[9][10] = CEL_PAREDE;
    j.mapa[11][10] = CEL_PAREDE;
    j.mapa[10][9] = CEL_PAREDE;
    j.mapa[10][11] = CEL_PORTAO;

    /* Antes: na colisao o portao segue fechado -> zumbi fica DIR_NENHUMA */
    j.vidas = 3;
    j.relogio_portoes = 5.0f;
    CHECK(fase_aplicar_colisao(&j) && j.zumbis[0].dir == DIR_NENHUMA,
          "na colisao o ciclo do portao nao reinicia (portao segue fechado)");

    /* Agora testa reinicio por tempo com 2 vidas e portao fechado -> deve abrir antes */
    j.vidas = 2;
    j.pontos_entrada_fase = 40;
    j.pontos = 340;
    j.relogio_portoes = 6.0f;
    for (int i = 0; i < j.qtd_kits - 1; i++) {
        j.kits[i].estado = KIT_ENTREGUE;
    }
    j.kits[j.qtd_kits - 1].estado = KIT_TRANSPORTADO;
    j.entregador.pilha[0] = j.qtd_kits - 1;
    j.entregador.qtd_pilha = 1;

    CHECK(fase_reiniciar_por_tempo(&j), "reinicio por tempo com vidas > 1 mantem partida ativa");
    CHECK(j.vidas == 1, "reinicio por tempo desconta 1 vida mantendo perdas anteriores (2 -> 1)");
    CHECK(j.pontos == 40, "pontuacao restaurada para pontos_entrada_fase (340 -> 40) sem -50");
    CHECK(j.tempo_restante == j.tempo_limite, "tempo_restante restaurado para tempo_limite");
    CHECK(j.relogio_portoes == 0.0f, "portoes reabertos e ciclo reiniciado (relogio = 0)");
    CHECK(j.zumbis[0].dir == DIR_DIREITA,
          "portao abriu ANTES de zumbis_inicializar(), permitindo direcao valida");
    CHECK(pos_igual(j.entregador.pos, j.entregador.pos_inicial) &&
          j.entregador.tempo_desde_passo == TEMPO_PRONTO &&
          j.entregador.qtd_pilha == 0,
          "entregador volta para pos_inicial com carga vazia");
    bool todos_no_chao = true;
    for (int i = 0; i < j.qtd_kits; i++) {
        if (j.kits[i].estado != KIT_NO_CHAO) {
            todos_no_chao = false;
        }
    }
    CHECK(todos_no_chao, "todos os kits (inclusive entregues) voltam ao chao");

    printf("9) Derrota ao zerar vidas e prioridade integrada (spec 2.12, 2.13, 2.14)\n");
    CHECK(jogo_nova_partida(&j), "nova partida para testar derrota por colisao");
    j.vidas = 1;
    j.pontos = 120;
    CHECK(!fase_aplicar_colisao(&j), "colisao na ultima vida retorna false (derrota)");
    CHECK(j.vidas == 0 && j.pontos == 70 && !j.ativo,
          "derrota por colisao: 0 vidas, 70 pontos e ativo = false");
    CHECK(strstr(j.mensagem, "Derrota") != NULL, "mensagem de derrota definida na colisao");

    CHECK(jogo_nova_partida(&j), "nova partida para testar derrota por tempo");
    j.vidas = 1;
    j.pontos_entrada_fase = 40;
    j.pontos = 240;
    j.tempo_restante = 0.0f;
    CHECK(!fase_reiniciar_por_tempo(&j), "tempo esgotado na ultima vida retorna false (derrota)");
    CHECK(j.vidas == 0 && j.pontos == 40 && j.tempo_restante == 0.0f && !j.ativo,
          "derrota por tempo: 0 vidas, pontos restaurados (40), tempo 0 e ativo = false");
    CHECK(strstr(j.mensagem, "Derrota") != NULL, "mensagem de derrota definida no tempo esgotado");

    /* Prioridade integrada: tempo esgota + contato zumbi no mesmo frame */
    CHECK(jogo_nova_partida(&j), "nova partida para testar prioridade integrada");
    j.vidas = 2;
    j.pontos_entrada_fase = 100;
    j.pontos = 300;
    j.tempo_restante = 0.1f;
    CHECK(fase_resolver_eventos_iniciais(&j, 0.2f, true) == EVENTO_TEMPO_ESGOTADO,
          "tempo + zumbi no mesmo frame resolve como EVENTO_TEMPO_ESGOTADO");
    CHECK(j.vidas == 1 && j.pontos == 100 && j.ativo,
          "perde apenas 1 vida e restaura pontos de entrada (100) sem -50 da colisao");

    j.vidas = 1;
    j.tempo_restante = 0.1f;
    CHECK(fase_resolver_eventos_iniciais(&j, 0.2f, true) == EVENTO_DERROTA &&
          j.vidas == 0 && !j.ativo,
          "ultima vida no tempo esgotado retorna EVENTO_DERROTA");

    CHECK(jogo_nova_partida(&j), "nova partida para testar colisao na ultima vida integrada");
    j.vidas = 1;
    j.pontos = 80;
    j.tempo_restante = 20.0f;
    CHECK(fase_resolver_eventos_iniciais(&j, 0.1f, true) == EVENTO_DERROTA &&
          j.vidas == 0 && j.pontos == 30 && !j.ativo,
          "ultima vida em colisao retorna EVENTO_DERROTA com -50 pontos");

    CHECK(!fase_aplicar_colisao(NULL) && !fase_reiniciar_por_tempo(NULL) &&
          fase_resolver_eventos_iniciais(NULL, 0.1f, true) == EVENTO_NENHUM,
          "funcoes T11 tratam NULL e partida inativa com seguranca");

    jogo_destruir(&j);
    CHECK(j.mapa == NULL && j.kits == NULL && j.zumbis == NULL, "memoria liberada");

    printf("\n%s (%d falha(s))\n", falhas == 0 ? "TODOS OS TESTES DA T11 E T12 PASSARAM" : "HA FALHAS", falhas);
    return falhas == 0 ? 0 : 1;
}

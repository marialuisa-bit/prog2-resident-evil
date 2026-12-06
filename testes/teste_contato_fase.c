/* Testes da T10 + T11 juntas: o contato detectado por colisao_detectar_contato
   alimenta fase_resolver_eventos_iniciais, como no main.c (spec 2.11 a 2.14).
   Os movimentos usam os modulos reais e um teclado falso. Rodar na raiz: make teste */
#include <stdlib.h>
#include <string.h>

#include "jogo.h"
#include "entregador.h"
#include "zumbi.h"
#include "fase.h"
#include "colisao.h"
#include "portao.h"
#include "teclado_falso.h"
#include "util_teste.h"

static Pos pos_de(int l, int c) { Pos p = { l, c }; return p; }

static bool mesma(Pos a, Pos b) { return a.linha == b.linha && a.coluna == b.coluna; }

/* area livre no meio do mapa, entregador em (10,10), zumbi 0 em (10,12) indo para a esquerda
   e os demais zumbis longe dali (no canto de cima) */
static void cenario(Jogo *j)
{
    jogo_nova_partida(j);
    for (int l = 6; l <= 14; l++)
        for (int c = 6; c <= 14; c++) j->mapa[l][c] = CEL_LIVRE;
    j->relogio_portoes = 0.0f;
    soltar_teclas();

    j->entregador.pos = j->entregador.pos_anterior = pos_de(10, 10);
    j->entregador.tempo_desde_passo = TEMPO_PRONTO;
    for (int i = 0; i < j->qtd_zumbis; i++) {
        Zumbi *z = &j->zumbis[i];
        z->dir = DIR_NENHUMA;
        z->tempo_desde_passo = 0.0f;
    }
    j->zumbis[0].pos = j->zumbis[0].pos_anterior = pos_de(10, 12);
    j->zumbis[0].dir = DIR_ESQUERDA;
}

/* um quadro, na mesma ordem do main.c */
static EventoFase quadro(Jogo *j, float dt)
{
    portoes_atualizar(j, dt);
    entregador_atualizar_movimento(j, dt);
    zumbis_atualizar(j, dt);
    return fase_resolver_eventos_iniciais(j, dt, colisao_detectar_contato(j));
}

int main(void)
{
    Jogo j;
    jogo_inicializar(&j);
    if (!jogo_nova_partida(&j)) return 1;

    printf("1) Contato real faz perder vida e pontos (spec 2.12)\n");
    cenario(&j);
    j.pontos = 130;
    j.pontos_entrada_fase = 0;
    j.tempo_restante = 100.0f;
    j.kits[0].estado = KIT_ENTREGUE;
    j.kits[1].estado = KIT_TRANSPORTADO;
    j.entregador.pilha[0] = 1;
    j.entregador.qtd_pilha = 1;
    Pos zumbi_inicial = j.zumbis[0].pos_inicial;
    j.zumbis[0].tempo_desde_passo = 0.49f;   /* da o passo para a esquerda neste quadro */

    teclas[KEY_D] = 1;   /* anda de (10,10) para (10,11) e o zumbi vem de (10,12): troca de lugar */
    EventoFase ev = quadro(&j, 0.02f);
    CHECK(ev == EVENTO_COLISAO_ZUMBI, "cruzar com o zumbi gera EVENTO_COLISAO_ZUMBI");
    CHECK(j.vidas == VIDAS_INICIAIS - 1 && j.pontos == 80, "perde 1 vida e 50 pontos");
    CHECK(j.entregador.qtd_pilha == 0 && j.kits[1].estado == KIT_NO_CHAO &&
          j.kits[0].estado == KIT_ENTREGUE, "devolve so o kit transportado; a entrega fica");
    CHECK(mesma(j.entregador.pos, j.entregador.pos_inicial), "entregador volta ao inicio");
    CHECK(mesma(j.zumbis[0].pos, zumbi_inicial) && j.zumbis[0].tempo_desde_passo == 0.0f,
          "zumbi volta ao inicio e espera 0,5 s");
    CHECK(j.tempo_restante < 100.0f && j.tempo_restante > 99.0f, "cronometro continua contando");

    printf("2) Entrar na celula do zumbi que sai no mesmo quadro (spec 2.11)\n");
    cenario(&j);
    j.zumbis[0].pos = j.zumbis[0].pos_anterior = pos_de(10, 11);
    j.zumbis[0].dir = DIR_DIREITA;
    j.zumbis[0].tempo_desde_passo = 0.49f;   /* da o passo logo neste quadro */
    int vidas = j.vidas;
    teclas[KEY_D] = 1;
    ev = quadro(&j, 0.02f);
    CHECK(ev == EVENTO_COLISAO_ZUMBI && j.vidas == vidas - 1,
          "o zumbi saiu da celula, mas o entregador entrou nela: contato");

    printf("3) Quase contato nao conta\n");
    cenario(&j);
    j.zumbis[0].pos = j.zumbis[0].pos_anterior = pos_de(10, 8);
    j.zumbis[0].dir = DIR_DIREITA;
    j.zumbis[0].tempo_desde_passo = 0.49f;
    vidas = j.vidas;
    teclas[KEY_D] = 1;   /* anda para a direita, afastando-se do zumbi que vem atras */
    ev = quadro(&j, 0.02f);
    CHECK(ev == EVENTO_NENHUM && j.vidas == vidas, "zumbi logo atras do entregador: sem contato");

    printf("4) Varios zumbis no mesmo quadro: uma unica vida (spec 2.11)\n");
    cenario(&j);
    j.zumbis[0].pos = j.zumbis[0].pos_anterior = pos_de(10, 10);
    j.zumbis[1].pos = j.zumbis[1].pos_anterior = pos_de(10, 10);
    vidas = j.vidas;
    ev = quadro(&j, 0.02f);
    CHECK(ev == EVENTO_COLISAO_ZUMBI && j.vidas == vidas - 1, "dois zumbis na mesma celula: perde 1 vida so");

    printf("5) Prioridade: tempo esgotado vence o contato (spec 2.14)\n");
    cenario(&j);
    j.zumbis[0].pos = j.zumbis[0].pos_anterior = pos_de(10, 10);
    j.pontos = 300;
    j.pontos_entrada_fase = 100;
    j.tempo_restante = 0.01f;
    vidas = j.vidas;
    ev = quadro(&j, 0.02f);
    CHECK(ev == EVENTO_TEMPO_ESGOTADO && j.vidas == vidas - 1 && j.pontos == 100,
          "perde 1 vida e volta a pontuacao de entrada, sem os 50 da colisao");

    printf("6) Nao ha entrega nem evacuacao no quadro em que o jogador e atingido (spec 2.11)\n");
    cenario(&j);
    for (int i = 0; i < j.qtd_kits; i++) j.kits[i].estado = KIT_ENTREGUE;
    j.entregador.qtd_pilha = 0;
    j.mapa[10][10] = CEL_SAIDA;
    j.zumbis[0].pos = j.zumbis[0].pos_anterior = pos_de(10, 10);
    ev = quadro(&j, 0.02f);
    CHECK(ev == EVENTO_COLISAO_ZUMBI && j.ativo && j.numero_fase == 1,
          "tocar o zumbi na saida nao conclui a fase");

    printf("7) Ultima vida: a partida termina na hora (spec 2.12)\n");
    cenario(&j);
    j.vidas = 1;
    j.pontos = 30;
    j.zumbis[0].pos = j.zumbis[0].pos_anterior = pos_de(10, 10);
    ev = quadro(&j, 0.02f);
    CHECK(ev == EVENTO_DERROTA && !j.ativo && j.vidas == 0 && j.pontos == 0,
          "EVENTO_DERROTA, partida inativa, vidas 0 e pontos sem ficar negativos");

    printf("8) Muitos quadros com zumbis soltos (estado sempre coerente)\n");
    srand(7);
    CHECK(jogo_nova_partida(&j), "nova partida");
    int erros = 0, perdas = 0, derrotas = 0;
    int tecla[4] = { KEY_W, KEY_S, KEY_A, KEY_D };
    for (long q = 0; q < 200000; q++) {
        if (!j.ativo) { derrotas++; if (!jogo_nova_partida(&j)) { erros++; break; } }
        soltar_teclas();
        teclas[tecla[rand() % 4]] = 1;
        int antes = j.vidas;
        EventoFase e = quadro(&j, 0.016f);
        if (e == EVENTO_COLISAO_ZUMBI || e == EVENTO_TEMPO_ESGOTADO) {
            perdas++;
            if (j.vidas != antes - 1) erros++;                           /* exatamente uma vida */
            if (!mesma(j.entregador.pos, j.entregador.pos_inicial)) erros++;
            if (j.entregador.qtd_pilha != 0) erros++;
        } else if (e != EVENTO_DERROTA && j.vidas != antes) {
            erros++;
        }
        if (j.ativo && (j.vidas < 1 || j.pontos < 0)) erros++;
    }
    printf("  colisoes ou tempos esgotados: %d, partidas perdidas: %d\n", perdas, derrotas);
    CHECK(erros == 0, "uma vida por evento, reposicionamento e pilha vazia sempre corretos");
    CHECK(perdas > 0, "o teste realmente provocou colisoes");

    jogo_destruir(&j);
    return resultado();
}

/* Integracao: joga os mapas ate o fim e roda quadros aleatorios.
   Usa os modulos reais na mesma ordem do main.c. */
#include <stdlib.h>
#include <string.h>

#include "jogo.h"
#include "save.h"
#include "entregador.h"
#include "zumbi.h"
#include "kits.h"
#include "fase.h"
#include "portao.h"
#include "teclado_falso.h"
#include "util_teste.h"

#define ARQ "teste_integracao.bin"

static const int DL[4] = {-1, 1, 0, 0};
static const int DC[4] = {0, 0, -1, 1};

/* anda ate o alvo pelo menor caminho (busca em largura a partir do alvo) */
static bool andar_ate(Jogo *j, Pos alvo)
{
    int tecla[4] = {KEY_W, KEY_S, KEY_A, KEY_D};
    int dist[LINHAS][COLUNAS];
    Pos fila[LINHAS * COLUNAS];
    int ini = 0, fim = 0;

    memset(dist, -1, sizeof(dist));
    dist[alvo.linha][alvo.coluna] = 0;
    fila[fim++] = alvo;
    while (ini < fim) {
        Pos p = fila[ini++];
        for (int k = 0; k < 4; k++) {
            Pos n = {p.linha + DL[k], p.coluna + DC[k]};
            if (n.linha < 0 || n.linha >= LINHAS || n.coluna < 0 || n.coluna >= COLUNAS) continue;
            if (j->mapa[n.linha][n.coluna] == CEL_PAREDE || dist[n.linha][n.coluna] >= 0) continue;
            dist[n.linha][n.coluna] = dist[p.linha][p.coluna] + 1;
            fila[fim++] = n;
        }
    }

    for (int quadro = 0; quadro < 60 * 600; quadro++) {
        Pos e = j->entregador.pos;
        if (e.linha == alvo.linha && e.coluna == alvo.coluna) { soltar_teclas(); return true; }
        if (dist[e.linha][e.coluna] < 0) break;
        soltar_teclas();
        for (int k = 0; k < 4; k++) {
            Pos n = {e.linha + DL[k], e.coluna + DC[k]};
            if (n.linha >= 0 && n.linha < LINHAS && n.coluna >= 0 && n.coluna < COLUNAS &&
                dist[n.linha][n.coluna] == dist[e.linha][e.coluna] - 1) {
                teclas[tecla[k]] = 1;
                break;
            }
        }
        portoes_atualizar(j, 1.0f / 60);
        entregador_atualizar_movimento(j, 1.0f / 60);
        if (fase_atualizar_cronometro(j, 1.0f / 60)) break;
    }
    soltar_teclas();
    return false;
}

static Pos achar(const Jogo *j, Celula c)
{
    for (int l = 0; l < LINHAS; l++)
        for (int k = 0; k < COLUNAS; k++)
            if (j->mapa[l][k] == c) return (Pos){l, k};
    return (Pos){0, 0};
}

static void apertar_espaco(Jogo *j)
{
    soltar_teclas();
    teclas[KEY_SPACE] = 1;
    kits_atualizar_interacao(j);
    soltar_teclas();
}

/* entrega um kit por vez e vai para a saida (sem zumbis) */
static EventoFase jogar_fase(Jogo *j)
{
    for (int i = 0; i < j->qtd_kits; i++) {
        if (!andar_ate(j, j->kits[i].pos_original)) return EVENTO_NENHUM;
        apertar_espaco(j);
        if (!andar_ate(j, achar(j, (Celula)(CEL_ABRIGO_A + j->kits[i].tipo)))) return EVENTO_NENHUM;
        apertar_espaco(j);
        if (j->kits[i].estado != KIT_ENTREGUE) return EVENTO_NENHUM;
    }
    if (!andar_ate(j, achar(j, CEL_SAIDA))) return EVENTO_NENHUM;
    return fase_verificar_evacuacao(j);
}

static bool estado_coerente(const Jogo *j)
{
    int transportados = 0;
    for (int i = 0; i < j->qtd_kits; i++) transportados += j->kits[i].estado == KIT_TRANSPORTADO;
    if (transportados != j->entregador.qtd_pilha || transportados > MAX_PILHA) return false;
    if (j->pontos < 0 || j->vidas < 1 || j->vidas > VIDAS_INICIAIS) return false;
    if (j->mapa[j->entregador.pos.linha][j->entregador.pos.coluna] == CEL_PAREDE) return false;
    for (int i = 0; i < j->qtd_zumbis; i++)
        if (j->mapa[j->zumbis[i].pos.linha][j->zumbis[i].pos.coluna] == CEL_PAREDE) return false;
    return true;
}

int main(void)
{
    srand(1);
    Jogo j;
    jogo_inicializar(&j);

    printf("1) Partida completa pelos mapas\n");
    CHECK(jogo_nova_partida(&j), "nova partida");
    EventoFase ev = EVENTO_FASE_CONCLUIDA;
    while (ev == EVENTO_FASE_CONCLUIDA) {
        int fase = j.numero_fase;
        ev = jogar_fase(&j);
        printf("  mapa%d:", fase);
        CHECK(ev == EVENTO_FASE_CONCLUIDA || ev == EVENTO_VITORIA, "concluido dentro do tempo");
    }
    CHECK(ev == EVENTO_VITORIA && !j.ativo, "vitoria depois do ultimo mapa");

    printf("2) Quadros aleatorios com colisoes, saves e cargas\n");
    CHECK(jogo_nova_partida(&j), "nova partida");
    int tecla[5] = {KEY_W, KEY_S, KEY_A, KEY_D, KEY_SPACE};
    int erros = 0;
    for (long q = 0; q < 100000; q++) {
        if (!j.ativo && !jogo_nova_partida(&j)) { erros++; break; }
        soltar_teclas();
        teclas[tecla[rand() % 5]] = 1;
        float dt = (float)(rand() % 100) / 1000.0f;
        portoes_atualizar(&j, dt);
        entregador_atualizar_movimento(&j, dt);
        zumbis_atualizar(&j, dt);
        if (fase_resolver_eventos_iniciais(&j, dt, rand() % 500 == 0) == EVENTO_NENHUM) {
            kits_atualizar_interacao(&j);
            fase_verificar_evacuacao(&j);
        }
        if (!j.ativo) continue;
        if (!estado_coerente(&j)) erros++;
        if (q % 1000 == 0 && (!jogo_salvar(&j, ARQ) || !jogo_carregar_save(&j, ARQ))) erros++;
    }
    CHECK(erros == 0, "pilha, pontos, vidas, paredes e save/load coerentes");

    jogo_destruir(&j);
    remove(ARQ);
    return resultado();
}

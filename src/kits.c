// thales (Pessoa A - T7: Kits e pilha)

#include <stddef.h>
#include "raylib.h"
#include "kits.h"
#include "jogo.h"

/* Helper interno: retorna o indice no vetor j->kits de um kit que esteja
   no chao (KIT_NO_CHAO) exatamente na posicao 'p', ou -1 se nao houver nenhum. */
static int buscar_kit_no_chao(const Jogo *j, Pos p)
{
    if (j == NULL || j->kits == NULL) {
        return -1;
    }

    for (int i = 0; i < j->qtd_kits; i++) {
        if (j->kits[i].estado == KIT_NO_CHAO &&
            j->kits[i].pos_original.linha == p.linha &&
            j->kits[i].pos_original.coluna == p.coluna) {
            return i;
        }
    }
    return -1;
}

/* Helper interno: verifica se a celula 'cel' e um abrigo e preenche
   'tipo_aceito' com o TipoKit correspondente (spec 2.2 e 2.7). */
static bool celula_eh_abrigo(Celula cel, TipoKit *tipo_aceito)
{
    switch (cel) {
        case CEL_ABRIGO_A:
            *tipo_aceito = KIT_A;
            return true;
        case CEL_ABRIGO_B:
            *tipo_aceito = KIT_B;
            return true;
        case CEL_ABRIGO_C:
            *tipo_aceito = KIT_C;
            return true;
        default:
            return false;
    }
}

/* Helper interno: retorna o caractere identificador do tipo de kit para mensagens. */
static char letra_tipo_kit(TipoKit tipo)
{
    switch (tipo) {
        case KIT_A: return 'A';
        case KIT_B: return 'B';
        default:    return 'C';
    }
}

/* Helper interno: tenta empilhar (push) o kit de indice 'id_kit' no topo
   da pilha do entregador (spec 2.7 e 2.8). */
static bool tentar_coletar_kit(Jogo *j, int id_kit)
{
    Entregador *ent = &j->entregador;

    if (ent->qtd_pilha >= MAX_PILHA) {
        jogo_definir_mensagem(j, "Carga cheia (3/3)");
        return false;
    }

    /* Empilha no topo (pilha[0] = base, pilha[qtd_pilha - 1] = topo) */
    ent->pilha[ent->qtd_pilha] = id_kit;
    ent->qtd_pilha++;

    j->kits[id_kit].estado = KIT_TRANSPORTADO;

    char msg[MAX_MSG];
    char letra = letra_tipo_kit(j->kits[id_kit].tipo);
    msg[0] = 'K'; msg[1] = 'i'; msg[2] = 't'; msg[3] = ' ';
    msg[4] = letra;
    msg[5] = ' '; msg[6] = 'c'; msg[7] = 'o'; msg[8] = 'l';
    msg[9] = 'e'; msg[10] = 't'; msg[11] = 'a'; msg[12] = 'd';
    msg[13] = 'o'; msg[14] = '\0';
    jogo_definir_mensagem(j, msg);

    return true;
}

/* Helper interno: tenta desempilhar (pop) e entregar apenas o kit do topo
   no abrigo correspondente (spec 2.7, 2.8 e 2.14). */
static bool tentar_entregar_kit(Jogo *j, TipoKit tipo_abrigo)
{
    Entregador *ent = &j->entregador;

    if (ent->qtd_pilha <= 0) {
        jogo_definir_mensagem(j, "Carga vazia para entregar");
        return false;
    }

    /* Consulta exclusivamente o topo da pilha (LIFO) */
    int indice_topo = ent->qtd_pilha - 1;
    int id_kit_topo = ent->pilha[indice_topo];

    if (j->kits[id_kit_topo].tipo != tipo_abrigo) {
        jogo_definir_mensagem(j, "Kit do topo incompativel com este abrigo");
        return false;
    }

    /* Desempilha o topo, marca como entregue e soma 100 pontos */
    ent->qtd_pilha--;
    j->kits[id_kit_topo].estado = KIT_ENTREGUE;
    j->pontos += PONTOS_ENTREGA;

    char msg[MAX_MSG];
    char letra = letra_tipo_kit(tipo_abrigo);
    msg[0] = 'K'; msg[1] = 'i'; msg[2] = 't'; msg[3] = ' ';
    msg[4] = letra;
    msg[5] = ' '; msg[6] = 'e'; msg[7] = 'n'; msg[8] = 't';
    msg[9] = 'r'; msg[10] = 'e'; msg[11] = 'g'; msg[12] = 'u';
    msg[13] = 'e'; msg[14] = ' '; msg[15] = '('; msg[16] = '+';
    msg[17] = '1'; msg[18] = '0'; msg[19] = '0'; msg[20] = ')';
    msg[21] = '\0';
    jogo_definir_mensagem(j, msg);

    return true;
}

bool kits_atualizar_interacao(Jogo *j)
{
    if (j == NULL || !j->ativo || j->mapa == NULL || j->kits == NULL) {
        return false;
    }

    /* Secao 2.7: a tecla espaco executa uma unica interacao por pressionamento */
    if (!IsKeyPressed(KEY_SPACE)) {
        return false;
    }

    Pos pos = j->entregador.pos;
    if (pos.linha < 0 || pos.linha >= LINHAS ||
        pos.coluna < 0 || pos.coluna >= COLUNAS) {
        return false;
    }

    /* 1. Verifica se o entregador esta sobre um abrigo (A, B ou C) */
    TipoKit tipo_abrigo;
    if (celula_eh_abrigo(j->mapa[pos.linha][pos.coluna], &tipo_abrigo)) {
        return tentar_entregar_kit(j, tipo_abrigo);
    }

    /* 2. Caso contrario, verifica se ha algum kit no chao na celula atual */
    int id_kit = buscar_kit_no_chao(j, pos);
    if (id_kit >= 0) {
        return tentar_coletar_kit(j, id_kit);
    }

    /* Espaco pressionado em piso livre sem kit nem abrigo nao faz nada */
    return false;
}

void kits_devolver_transportados(Jogo *j)
{
    if (j == NULL) {
        return;
    }

    /* Devolve apenas os kits que estavam sendo transportados na pilha;
       kits ja entregues (KIT_ENTREGUE) permanecem entregues (spec 2.8 e 2.12). */
    for (int i = 0; i < j->entregador.qtd_pilha; i++) {
        int id_kit = j->entregador.pilha[i];
        if (j->kits != NULL && id_kit >= 0 && id_kit < j->qtd_kits) {
            j->kits[id_kit].estado = KIT_NO_CHAO;
        }
    }

    j->entregador.qtd_pilha = 0;
}

void kits_resetar_todos(Jogo *j)
{
    if (j == NULL) {
        return;
    }

    /* Reinicio da fase por falta de tempo: todos os kits voltam ao chao,
       inclusive os ja entregues (spec 2.13). */
    if (j->kits != NULL) {
        for (int i = 0; i < j->qtd_kits; i++) {
            j->kits[i].estado = KIT_NO_CHAO;
        }
    }

    j->entregador.qtd_pilha = 0;
}
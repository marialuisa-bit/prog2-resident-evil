//malu 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "save.h"
#include "jogo.h"

static bool pos_valida(Pos p)
{
    return p.linha >= 0 && p.linha < LINHAS && p.coluna >= 0 && p.coluna < COLUNAS;
}

/* Intervalo parcial de movimento: finito e nao negativo (descarta NaN e infinito,
   que deixariam o personagem parado para sempre). */
static bool intervalo_valido(float t)
{
    return t >= 0.0f && t < 1000000.0f;
}

/* A pilha do entregador precisa bater com o estado dos kits: so os kits da pilha
   estao KIT_TRANSPORTADO, e nenhum aparece duas vezes. */
static bool pilha_coerente(const Jogo *n)
{
    const Entregador *e = &n->entregador;
    int transportados = 0;

    for (int i = 0; i < n->qtd_kits; i++) {
        if (n->kits[i].estado == KIT_TRANSPORTADO) {
            transportados++;
        }
    }
    if (transportados != e->qtd_pilha) {
        return false;
    }
    for (int i = 0; i < e->qtd_pilha; i++) {
        if (n->kits[e->pilha[i]].estado != KIT_TRANSPORTADO) {
            return false;
        }
        for (int k = 0; k < i; k++) {
            if (e->pilha[k] == e->pilha[i]) {
                return false;
            }
        }
    }
    return true;
}

/* Confere se os dados lidos fazem sentido (evita indices fora dos limites). */
static bool conteudo_valido(const Jogo *n)
{
    const Entregador *e = &n->entregador;

    if (!pos_valida(e->pos) || !pos_valida(e->pos_anterior) || !pos_valida(e->pos_inicial) ||
        !intervalo_valido(e->tempo_desde_passo)) {
        return false;
    }
    if (e->qtd_pilha < 0 || e->qtd_pilha > MAX_PILHA) {
        return false;
    }
    for (int i = 0; i < e->qtd_pilha; i++) {
        if (e->pilha[i] < 0 || e->pilha[i] >= n->qtd_kits) {
            return false;
        }
    }
    for (int i = 0; i < LINHAS; i++) {
        for (int k = 0; k < COLUNAS; k++) {
            if ((unsigned int)n->mapa[i][k] > (unsigned int)CEL_SAIDA) {
                return false;
            }
        }
    }
    for (int i = 0; i < n->qtd_kits; i++) {
        const Kit *kit = &n->kits[i];
        if ((unsigned int)kit->tipo > (unsigned int)KIT_C ||
            (unsigned int)kit->estado > (unsigned int)KIT_ENTREGUE ||
            !pos_valida(kit->pos_original)) {
            return false;
        }
    }
    if (!pilha_coerente(n)) {
        return false;
    }
    if (n->mapa[e->pos.linha][e->pos.coluna] == CEL_PAREDE) {
        return false;
    }
    for (int i = 0; i < n->qtd_zumbis; i++) {
        const Zumbi *z = &n->zumbis[i];
        if (!pos_valida(z->pos) || !pos_valida(z->pos_anterior) || !pos_valida(z->pos_inicial) ||
            (unsigned int)z->dir > (unsigned int)DIR_DIREITA ||
            !intervalo_valido(z->tempo_desde_passo) ||
            n->mapa[z->pos.linha][z->pos.coluna] == CEL_PAREDE) {
            return false;
        }
    }
    return true;
}

/* Le o arquivo para dentro de 'novo'. Retorna NULL se deu certo, ou o texto do erro.
   Quem chama libera 'novo' em caso de erro. */
static const char *ler_save(FILE *f, Jogo *novo)
{
    CabecalhoSave cab;

    if (fread(&cab, sizeof(cab), 1, f) != 1) {
        return "Save corrompido (cabecalho)";
    }
    if (memcmp(cab.assinatura, SAVE_ASSINATURA, sizeof(cab.assinatura)) != 0) {
        return "Arquivo de save invalido";
    }
    if (cab.versao != SAVE_VERSAO) {
        return "Versao de save incompativel";
    }
    if (cab.numero_fase < 1 || cab.vidas < 1 || cab.vidas > VIDAS_INICIAIS || cab.pontos < 0 ||
        cab.pontos_entrada_fase < 0) {
        return "Save invalido (dados da partida)";
    }
    if (!(cab.tempo_limite > 0.0f) || !(cab.tempo_restante >= 0.0f) ||
        !(cab.tempo_restante <= cab.tempo_limite) || !(cab.relogio_portoes >= 0.0f) ||
        !(cab.relogio_portoes < 2.0f * DURACAO_PORTAO)) {
        return "Save invalido (tempos)";
    }
    if (cab.qtd_kits < 1 || cab.qtd_kits > MAX_ENTIDADES ||
        cab.qtd_zumbis < 1 || cab.qtd_zumbis > MAX_ENTIDADES) {
        return "Save invalido (quantidades)";
    }

    /* Confere o tamanho do arquivo ANTES de alocar memoria. */
    long inicio_corpo = ftell(f);
    if (inicio_corpo < 0 || fseek(f, 0, SEEK_END) != 0) {
        return "Falha ao medir o save";
    }
    long fim = ftell(f);
    if (fim < 0 || fseek(f, inicio_corpo, SEEK_SET) != 0) {
        return "Falha ao medir o save";
    }
    long esperado = (long)sizeof(Entregador)
                  + (long)LINHAS * COLUNAS * (long)sizeof(Celula)
                  + (long)cab.qtd_kits * (long)sizeof(Kit)
                  + (long)cab.qtd_zumbis * (long)sizeof(Zumbi);
    if (fim - inicio_corpo != esperado) {
        return "Save corrompido (tamanho)";
    }

    /* Agora e seguro alocar. */
    novo->mapa = jogo_alocar_mapa();
    novo->kits = calloc((size_t)cab.qtd_kits, sizeof(Kit));
    novo->zumbis = calloc((size_t)cab.qtd_zumbis, sizeof(Zumbi));
    if (novo->mapa == NULL || novo->kits == NULL || novo->zumbis == NULL) {
        return "Memoria insuficiente";
    }
    novo->qtd_kits = cab.qtd_kits;
    novo->qtd_zumbis = cab.qtd_zumbis;

    if (fread(&novo->entregador, sizeof(Entregador), 1, f) != 1) {
        return "Save corrompido (entregador)";
    }
    for (int i = 0; i < LINHAS; i++) {
        if (fread(novo->mapa[i], sizeof(Celula), COLUNAS, f) != COLUNAS) {
            return "Save corrompido (mapa)";
        }
    }
    if (fread(novo->kits, sizeof(Kit), (size_t)cab.qtd_kits, f) != (size_t)cab.qtd_kits) {
        return "Save corrompido (kits)";
    }
    if (fread(novo->zumbis, sizeof(Zumbi), (size_t)cab.qtd_zumbis, f) != (size_t)cab.qtd_zumbis) {
        return "Save corrompido (zumbis)";
    }

    novo->numero_fase = cab.numero_fase;
    novo->vidas = cab.vidas;
    novo->pontos = cab.pontos;
    novo->pontos_entrada_fase = cab.pontos_entrada_fase;
    novo->tempo_limite = cab.tempo_limite;
    novo->tempo_restante = cab.tempo_restante;
    novo->relogio_portoes = cab.relogio_portoes;

    if (!conteudo_valido(novo)) {
        return "Save invalido (conteudo)";
    }
    return NULL;
}

bool jogo_carregar_save(Jogo *j, const char *caminho)
{
    FILE *f = fopen(caminho, "rb");
    if (f == NULL) {
        jogo_definir_mensagem(j, "Nenhum salvamento encontrado");
        return false;
    }

    /* Le tudo para um Jogo temporario: se algo falhar, *j continua intacto. */
    Jogo novo;
    jogo_inicializar(&novo);
    const char *erro = ler_save(f, &novo);
    fclose(f);

    if (erro != NULL) {
        jogo_liberar_fase(&novo);
        jogo_definir_mensagem(j, erro);
        return false;
    }

    novo.zumbis_inteligentes = j->zumbis_inteligentes;   /* opcao do menu: continua valendo */
    novo.som_mudo = j->som_mudo;
    jogo_destruir(j);   /* libera a partida antiga */
    *j = novo;          /* os ponteiros de 'novo' agora pertencem a *j */
    j->ativo = true;
    jogo_definir_mensagem(j, "Jogo carregado");
    return true;
}
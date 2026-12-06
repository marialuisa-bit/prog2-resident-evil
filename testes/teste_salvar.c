/* Testes da T14: salvar a partida (ida e volta com a T15).
   Rodar na raiz do projeto (precisa dos mapas): make teste */
#include <stdio.h>
#include <string.h>

#include "jogo.h"
#include "save.h"

static int falhas = 0;

#define CHECK(cond, texto)                                         \
    do {                                                           \
        if (cond) { printf("  [OK]    %s\n", texto); }             \
        else      { printf("  [FALHA] %s\n", texto); falhas++; }   \
    } while (0)

#define ARQ "teste_salvar.bin"

static bool arquivo_existe(const char *caminho)
{
    FILE *f = fopen(caminho, "rb");
    if (f == NULL) return false;
    fclose(f);
    return true;
}

static long tamanho_arquivo(const char *caminho)
{
    FILE *f = fopen(caminho, "rb");
    if (f == NULL) return -1;
    fseek(f, 0, SEEK_END);
    long t = ftell(f);
    fclose(f);
    return t;
}

static bool pos_igual(Pos a, Pos b)
{
    return a.linha == b.linha && a.coluna == b.coluna;
}

/* Compara todo o estado de duas partidas (ponteiros devem ser diferentes). */
static bool partidas_iguais(const Jogo *a, const Jogo *b)
{
    if (a->numero_fase != b->numero_fase || a->vidas != b->vidas || a->pontos != b->pontos ||
        a->pontos_entrada_fase != b->pontos_entrada_fase ||
        a->tempo_limite != b->tempo_limite || a->tempo_restante != b->tempo_restante ||
        a->relogio_portoes != b->relogio_portoes ||
        a->qtd_kits != b->qtd_kits || a->qtd_zumbis != b->qtd_zumbis) {
        return false;
    }
    const Entregador *x = &a->entregador, *y = &b->entregador;
    if (!pos_igual(x->pos, y->pos) || !pos_igual(x->pos_anterior, y->pos_anterior) ||
        !pos_igual(x->pos_inicial, y->pos_inicial) || x->qtd_pilha != y->qtd_pilha ||
        x->tempo_desde_passo != y->tempo_desde_passo) {
        return false;
    }
    for (int i = 0; i < x->qtd_pilha; i++) {
        if (x->pilha[i] != y->pilha[i]) return false;
    }
    for (int i = 0; i < LINHAS; i++) {
        if (memcmp(a->mapa[i], b->mapa[i], COLUNAS * sizeof(Celula)) != 0) return false;
    }
    for (int i = 0; i < a->qtd_kits; i++) {
        const Kit *k1 = &a->kits[i], *k2 = &b->kits[i];
        if (k1->id != k2->id || k1->tipo != k2->tipo || k1->estado != k2->estado ||
            !pos_igual(k1->pos_original, k2->pos_original)) return false;
    }
    for (int i = 0; i < a->qtd_zumbis; i++) {
        const Zumbi *z1 = &a->zumbis[i], *z2 = &b->zumbis[i];
        if (!pos_igual(z1->pos, z2->pos) || !pos_igual(z1->pos_anterior, z2->pos_anterior) ||
            !pos_igual(z1->pos_inicial, z2->pos_inicial) || z1->dir != z2->dir ||
            z1->tempo_desde_passo != z2->tempo_desde_passo) return false;
    }
    return true;
}

int main(void)
{
    printf("Testes da T14 (salvar)\n");

    Jogo jogo;
    jogo_inicializar(&jogo);
    CHECK(jogo_nova_partida(&jogo), "nova partida (mapa1.txt) para ter o que salvar");

    /* Deixa o estado diferente do inicial, pra provar que tudo eh gravado. */
    jogo.numero_fase = 2;
    jogo.vidas = 2;
    jogo.pontos = 350;
    jogo.pontos_entrada_fase = 200;
    jogo.tempo_restante = jogo.tempo_limite - 12.5f;
    jogo.relogio_portoes = 5.25f;
    jogo.entregador.pos_anterior.coluna += 1;
    jogo.entregador.tempo_desde_passo = 0.1f;
    jogo.entregador.qtd_pilha = 2;
    jogo.entregador.pilha[0] = 0;
    jogo.entregador.pilha[1] = jogo.qtd_kits - 1;
    jogo.kits[0].estado = KIT_TRANSPORTADO;
    jogo.kits[jogo.qtd_kits - 1].estado = KIT_TRANSPORTADO;
    if (jogo.qtd_kits > 2) jogo.kits[1].estado = KIT_ENTREGUE;
    jogo.zumbis[0].dir = DIR_DIREITA;
    jogo.zumbis[0].tempo_desde_passo = 0.3f;

    remove(ARQ);
    CHECK(jogo_salvar(&jogo, ARQ), "salvar partida ativa retorna true");
    CHECK(arquivo_existe(ARQ), "arquivo de save foi criado");

    long esperado = (long)sizeof(CabecalhoSave) + (long)sizeof(Entregador)
                  + (long)LINHAS * COLUNAS * (long)sizeof(Celula)
                  + (long)jogo.qtd_kits * (long)sizeof(Kit)
                  + (long)jogo.qtd_zumbis * (long)sizeof(Zumbi);
    CHECK(tamanho_arquivo(ARQ) == esperado, "tamanho do arquivo bate com o formato de save.h");

    FILE *f = fopen(ARQ, "rb");
    char sig[8] = {0};
    if (f != NULL) { fread(sig, 1, 8, f); fclose(f); }
    CHECK(memcmp(sig, SAVE_ASSINATURA, 8) == 0, "arquivo comeca com a assinatura RESEVIL");

    /* Ida e volta: carregar numa partida diferente e comparar tudo. */
    Jogo outro;
    jogo_inicializar(&outro);
    CHECK(jogo_nova_partida(&outro), "segunda partida (estado inicial) para receber o save");
    CHECK(jogo_carregar_save(&outro, ARQ), "carregar o save gravado retorna true");
    CHECK(outro.ativo, "partida carregada esta ativa");
    CHECK(partidas_iguais(&jogo, &outro), "todos os campos restaurados (fase, vidas, pontos, tempos, pilha, kits, zumbis, mapa)");
    CHECK(outro.mapa != jogo.mapa && outro.kits != jogo.kits && outro.zumbis != jogo.zumbis,
          "ponteiros da partida carregada sao novos");

    /* Salvar de novo por cima de um save existente. */
    jogo.pontos = 999;
    CHECK(jogo_salvar(&jogo, ARQ), "sobrescrever um save existente funciona");
    CHECK(jogo_carregar_save(&outro, ARQ) && outro.pontos == 999, "o save sobrescrito tem o conteudo novo");

    /* Casos de falha. */
    CHECK(!jogo_salvar(NULL, ARQ), "Jogo NULL retorna false");
    CHECK(!jogo_salvar(&jogo, NULL), "caminho NULL retorna false");
    CHECK(!jogo_salvar(&jogo, "pasta_que_nao_existe/save.bin"), "caminho impossivel retorna false");

    jogo.ativo = false;
    remove(ARQ);
    CHECK(!jogo_salvar(&jogo, ARQ), "partida inativa nao eh salva");
    CHECK(!arquivo_existe(ARQ), "partida inativa nao cria arquivo");
    jogo.ativo = true;

    /* Falha nao pode destruir um save bom que ja existia. */
    CHECK(jogo_salvar(&jogo, ARQ), "grava um save bom");
    long tam_bom = tamanho_arquivo(ARQ);
    Celula **mapa_guardado = jogo.mapa;
    jogo.mapa = NULL;
    CHECK(!jogo_salvar(&jogo, ARQ), "mapa NULL retorna false");
    jogo.mapa = mapa_guardado;
    CHECK(tamanho_arquivo(ARQ) == tam_bom, "save anterior continua intacto apos falha");

    /* Muitos saves seguidos (vazamento de handle/memoria apareceria aqui). */
    bool todos_ok = true;
    for (int i = 0; i < 200; i++) {
        if (!jogo_salvar(&jogo, ARQ)) { todos_ok = false; break; }
    }
    CHECK(todos_ok, "200 saves seguidos sem falha");

    jogo_destruir(&jogo);
    jogo_destruir(&outro);
    CHECK(jogo.mapa == NULL && jogo.kits == NULL && jogo.zumbis == NULL, "memoria liberada");
    remove(ARQ);

    if (falhas == 0) printf("\nTODOS OS TESTES PASSARAM (0 falha(s))\n");
    else             printf("\n%d TESTE(S) FALHARAM\n", falhas);
    return falhas == 0 ? 0 : 1;
}

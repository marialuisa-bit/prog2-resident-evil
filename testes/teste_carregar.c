//malu
/* Testes da T15: carregar o save.
   Os arquivos sao gravados pela T14 (jogo_salvar), entao o teste cobre o caminho
   completo salvar -> carregar. Rodar na raiz do projeto: make teste */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "jogo.h"
#include "save.h"

static int falhas = 0;

#define CHECK(cond, texto)                                         \
    do {                                                           \
        if (cond) { printf("  [OK]    %s\n", texto); }             \
        else      { printf("  [FALHA] %s\n", texto); falhas++; }   \
    } while (0)

#define ARQ "teste_save.bin"

/* Grava com a funcao oficial da T14 (src/salvar.c). */
static bool gravar(const Jogo *j, const char *caminho)
{
    return jogo_salvar(j, caminho);
}

static void alterar_byte(const char *caminho, long posicao, unsigned char valor)
{
    FILE *f = fopen(caminho, "r+b");
    if (f != NULL) {
        fseek(f, posicao, SEEK_SET);
        fwrite(&valor, 1, 1, f);
        fclose(f);
    }
}

static void truncar(const char *caminho, long bytes_a_remover)
{
    FILE *f = fopen(caminho, "rb");
    fseek(f, 0, SEEK_END);
    long tam = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = malloc((size_t)tam);
    size_t lidos = fread(buf, 1, (size_t)tam, f);
    fclose(f);
    f = fopen(caminho, "wb");
    fwrite(buf, 1, lidos - (size_t)bytes_a_remover, f);
    fclose(f);
    free(buf);
}

static void acrescentar_lixo(const char *caminho)
{
    FILE *f = fopen(caminho, "ab");
    fwrite("lixo", 1, 4, f);
    fclose(f);
}

/* Cria a partida de referencia, com estado "no meio do jogo". */
static void montar_partida(Jogo *j)
{
    jogo_nova_partida(j);
    j->vidas = 2;
    j->pontos = 300;
    j->pontos_entrada_fase = 100;
    j->tempo_restante = 100.5f;
    j->relogio_portoes = 5.0f;
    j->entregador.pos.linha = 5;
    j->entregador.pos.coluna = 7;
    j->entregador.pos_anterior.linha = 5;
    j->entregador.pos_anterior.coluna = 6;
    j->entregador.tempo_desde_passo = 0.2f;
    j->entregador.qtd_pilha = 1;
    j->entregador.pilha[0] = 1;
    j->kits[0].estado = KIT_ENTREGUE;
    j->kits[1].estado = KIT_TRANSPORTADO;
    j->zumbis[0].dir = DIR_DIREITA;
    j->zumbis[0].tempo_desde_passo = 0.25f;
    j->mapa[3][3] = CEL_PORTAO;
}

int main(void)
{
    Jogo a, b;
    jogo_inicializar(&a);
    jogo_inicializar(&b);

    montar_partida(&a);
    CHECK(gravar(&a, ARQ), "gravador de teste escreveu o arquivo");

    printf("1) Carregar um save valido\n");
    CHECK(jogo_carregar_save(&b, ARQ), "carregar retorna true");
    CHECK(b.ativo, "partida ativa depois de carregar");
    CHECK(b.numero_fase == a.numero_fase, "numero da fase");
    CHECK(b.vidas == 2 && b.pontos == 300 && b.pontos_entrada_fase == 100, "vidas e pontuacoes");
    CHECK(b.tempo_limite == a.tempo_limite && b.tempo_restante == 100.5f, "tempos");
    CHECK(b.relogio_portoes == 5.0f, "posicao no ciclo dos portoes");
    CHECK(b.entregador.pos.linha == 5 && b.entregador.pos.coluna == 7, "posicao do entregador");
    CHECK(b.entregador.tempo_desde_passo == 0.2f, "intervalo parcial do entregador");
    CHECK(b.entregador.qtd_pilha == 1 && b.entregador.pilha[0] == 1, "pilha");
    CHECK(b.qtd_kits == a.qtd_kits && b.kits[0].estado == KIT_ENTREGUE &&
          b.kits[1].estado == KIT_TRANSPORTADO && b.kits[2].estado == KIT_NO_CHAO, "kits e estados");
    CHECK(b.qtd_zumbis == a.qtd_zumbis && b.zumbis[0].dir == DIR_DIREITA &&
          b.zumbis[0].tempo_desde_passo == 0.25f, "zumbis, direcao e intervalo");
    CHECK(b.mapa[3][3] == CEL_PORTAO && b.mapa[18][37] == CEL_SAIDA && b.mapa[0][0] == CEL_PAREDE,
          "mapa reconstruido");
    CHECK(b.mapa != a.mapa && b.kits != a.kits && b.zumbis != a.zumbis,
          "ponteiros sao novos (nada de enderecos gravados)");

    printf("2) Falhas nao destroem a partida atual\n");
    Celula **mapa_b = b.mapa;
    int pontos_b = b.pontos;

    CHECK(!jogo_carregar_save(&b, "nao_existe.bin"), "arquivo inexistente retorna false");
    CHECK(b.mapa == mapa_b && b.pontos == pontos_b && b.ativo, "estado intacto (inexistente)");
    CHECK(strstr(b.mensagem, "Nenhum") != NULL, "mensagem informa que nao ha save");

    gravar(&a, ARQ);
    truncar(ARQ, 10);
    CHECK(!jogo_carregar_save(&b, ARQ), "arquivo truncado retorna false");
    CHECK(b.mapa == mapa_b && b.pontos == pontos_b, "estado intacto (truncado)");

    gravar(&a, ARQ);
    acrescentar_lixo(ARQ);
    CHECK(!jogo_carregar_save(&b, ARQ), "arquivo com bytes sobrando retorna false");
    CHECK(b.mapa == mapa_b && b.pontos == pontos_b, "estado intacto (bytes sobrando)");

    gravar(&a, ARQ);
    alterar_byte(ARQ, 0, 'X');
    CHECK(!jogo_carregar_save(&b, ARQ), "assinatura errada retorna false");
    CHECK(b.mapa == mapa_b && b.pontos == pontos_b, "estado intacto (assinatura)");

    gravar(&a, ARQ);
    alterar_byte(ARQ, (long)offsetof(CabecalhoSave, versao), 99);
    CHECK(!jogo_carregar_save(&b, ARQ), "versao diferente retorna false");
    CHECK(b.mapa == mapa_b && b.pontos == pontos_b, "estado intacto (versao)");

    {
        FILE *f = fopen(ARQ, "wb");
        fwrite("abc", 1, 3, f);
        fclose(f);
    }
    CHECK(!jogo_carregar_save(&b, ARQ), "arquivo minusculo retorna false");
    CHECK(b.mapa == mapa_b && b.pontos == pontos_b, "estado intacto (minusculo)");

    a.entregador.pilha[0] = 99;            /* id de kit que nao existe */
    gravar(&a, ARQ);
    CHECK(!jogo_carregar_save(&b, ARQ), "pilha com id invalido retorna false");
    CHECK(b.mapa == mapa_b && b.pontos == pontos_b, "estado intacto (conteudo invalido)");
    a.entregador.pilha[0] = 1;

    /* saves bem formados, mas com dados que o jogo nunca geraria */
    a.kits[1].estado = KIT_NO_CHAO;        /* pilha aponta para kit que nao esta transportado */
    gravar(&a, ARQ);
    CHECK(!jogo_carregar_save(&b, ARQ), "pilha que nao bate com o estado dos kits retorna false");
    CHECK(b.mapa == mapa_b && b.pontos == pontos_b, "estado intacto (pilha incoerente)");
    a.kits[1].estado = KIT_TRANSPORTADO;

    a.kits[2].estado = KIT_TRANSPORTADO;   /* kit transportado que nao esta na pilha */
    gravar(&a, ARQ);
    CHECK(!jogo_carregar_save(&b, ARQ), "kit transportado fora da pilha retorna false");
    a.kits[2].estado = KIT_NO_CHAO;

    a.entregador.qtd_pilha = 2;            /* o mesmo kit duas vezes na pilha */
    a.entregador.pilha[1] = 1;
    a.kits[2].estado = KIT_TRANSPORTADO;   /* contagem bate (2 e 2), mas o id 1 repete */
    gravar(&a, ARQ);
    CHECK(!jogo_carregar_save(&b, ARQ), "kit repetido na pilha retorna false");
    a.entregador.qtd_pilha = 1;
    a.kits[2].estado = KIT_NO_CHAO;

    {
        unsigned int bits = 0x7fc00000u;   /* NaN */
        float nan;
        memcpy(&nan, &bits, sizeof(nan));
        a.entregador.tempo_desde_passo = nan;
        gravar(&a, ARQ);
        CHECK(!jogo_carregar_save(&b, ARQ), "intervalo do entregador NaN retorna false");
        a.entregador.tempo_desde_passo = 0.2f;
        a.zumbis[0].tempo_desde_passo = -1.0f;
        gravar(&a, ARQ);
        CHECK(!jogo_carregar_save(&b, ARQ), "intervalo de zumbi negativo retorna false");
        a.zumbis[0].tempo_desde_passo = 0.25f;
    }

    a.entregador.pos = (Pos){0, 0};        /* canto: parede */
    gravar(&a, ARQ);
    CHECK(!jogo_carregar_save(&b, ARQ), "entregador dentro da parede retorna false");
    a.entregador.pos = (Pos){5, 7};

    gravar(&a, ARQ);
    CHECK(jogo_carregar_save(&b, ARQ) && b.pontos == 300, "apos corrigir os dados o save volta a carregar");
    pontos_b = b.pontos;
    mapa_b = b.mapa;

    printf("3) Carregar varias vezes (sem vazar)\n");
    gravar(&a, ARQ);
    bool tudo_ok = true;
    for (int i = 0; i < 500; i++) {
        tudo_ok = tudo_ok && jogo_carregar_save(&b, ARQ);
    }
    CHECK(tudo_ok && b.pontos == 300, "500 carregamentos seguidos");

    remove(ARQ);
    jogo_destruir(&a);
    jogo_destruir(&b);

    printf("\n%s (%d falha(s))\n", falhas == 0 ? "TODOS OS TESTES PASSARAM" : "HA FALHAS", falhas);
    return falhas == 0 ? 0 : 1;
}
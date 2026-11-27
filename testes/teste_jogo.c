/* Testes da T3: ciclo de vida da partida e sequencia de fases.
   Rodar na raiz do projeto (onde estao mapa1.txt, mapa2.txt...): make teste */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "jogo.h"

static int falhas = 0;

#define CHECK(cond, texto)                                         \
    do {                                                           \
        if (cond) { printf("  [OK]    %s\n", texto); }             \
        else      { printf("  [FALHA] %s\n", texto); falhas++; }   \
    } while (0)

int main(void)
{
    Jogo j;

    printf("1) jogo_inicializar\n");
    jogo_inicializar(&j);
    CHECK(!j.ativo && j.mapa == NULL && j.kits == NULL && j.zumbis == NULL,
          "tudo zerado e ponteiros NULL");

    printf("2) jogo_nova_partida\n");
    CHECK(jogo_nova_partida(&j), "nova partida retorna true");
    CHECK(j.ativo, "partida ativa");
    CHECK(j.numero_fase == 1, "comeca na fase 1");
    CHECK(j.vidas == VIDAS_INICIAIS && j.pontos == 0, "3 vidas e 0 pontos");
    CHECK(j.mapa != NULL && j.kits != NULL && j.zumbis != NULL, "mapa, kits e zumbis alocados");
    CHECK(j.qtd_kits > 0 && j.qtd_zumbis > 0, "quantidades lidas do mapa");
    CHECK(j.tempo_limite > 0 && j.tempo_restante == j.tempo_limite, "tempo restante = limite");
    CHECK(j.entregador.qtd_pilha == 0, "carga vazia");

    printf("3) jogo_proxima_fase preserva vidas e pontos\n");
    j.vidas = 2;
    j.pontos = 250;
    j.entregador.qtd_pilha = 2;           /* simula carga na saida da fase */
    j.tempo_restante = 10.0f;
    j.relogio_portoes = 5.0f;
    int fases = 1;
    ResultadoFase r;
    while ((r = jogo_proxima_fase(&j)) == FASE_OK) {
        fases++;
        CHECK(j.numero_fase == fases, "numero da fase avancou");
        CHECK(j.vidas == 2 && j.pontos == 250, "vidas e pontos preservados");
        CHECK(j.pontos_entrada_fase == 250, "pontuacao de entrada registrada");
        CHECK(j.entregador.qtd_pilha == 0, "carga vazia na fase nova");
        CHECK(j.tempo_restante == j.tempo_limite && j.relogio_portoes == 0.0f,
              "cronometro e portoes reiniciados");
    }
    printf("   (fases encontradas: %d)\n", fases);

    printf("4) depois da ultima fase = vitoria\n");
    CHECK(r == FASE_SEM_ARQUIVO, "proxima fase inexistente retorna FASE_SEM_ARQUIVO");
    CHECK(j.ativo && j.mapa != NULL && j.numero_fase == fases, "estado da ultima fase intacto");

    printf("5) fase inexistente\n");
    CHECK(jogo_carregar_fase(&j, 9999) == FASE_SEM_ARQUIVO, "mapa9999 nao existe");

    printf("6) mapa1.txt ausente nao destroi a partida atual\n");
    int vidas_antes = j.vidas;
    Celula **mapa_antes = j.mapa;
    if (chdir("testes") == 0) {            /* pasta sem mapa1.txt */
        CHECK(!jogo_nova_partida(&j), "nova partida falha sem mapa1.txt");
        CHECK(strstr(j.mensagem, "mapa1") != NULL, "mensagem de erro definida");
        CHECK(j.ativo && j.mapa == mapa_antes && j.vidas == vidas_antes,
              "partida anterior continua intacta");
        if (chdir("..") != 0) {
            printf("  nao foi possivel voltar para a raiz\n");
            return 1;
        }
    } else {
        printf("  [PULADO] rode na raiz do projeto (pasta testes nao encontrada)\n");
    }

    printf("7) nova partida substitui a antiga (sem vazar)\n");
    for (int i = 0; i < 200; i++) {
        if (!jogo_nova_partida(&j)) {
            falhas++;
            break;
        }
    }
    CHECK(j.ativo && j.numero_fase == 1 && j.vidas == VIDAS_INICIAIS && j.pontos == 0,
          "200 novas partidas seguidas funcionam");

    printf("8) jogo_destruir\n");
    jogo_destruir(&j);
    CHECK(!j.ativo && j.mapa == NULL && j.kits == NULL && j.zumbis == NULL,
          "tudo liberado e ponteiros NULL");
    jogo_destruir(&j);
    CHECK(true, "chamar destruir duas vezes nao quebra");

    printf("\n%s (%d falha(s))\n", falhas == 0 ? "TODOS OS TESTES PASSARAM" : "HA FALHAS", falhas);
    return falhas == 0 ? 0 : 1;
}
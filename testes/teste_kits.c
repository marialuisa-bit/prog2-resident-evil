/* Testes da T7: coleta, entrega e pilha (spec 2.7 e 2.8). */
#include "jogo.h"
#include "kits.h"
#include "teclado_falso.h"
#include "util_teste.h"

static bool apertar_espaco(Jogo *j)
{
    soltar_teclas();
    teclas[KEY_SPACE] = 1;
    bool r = kits_atualizar_interacao(j);
    soltar_teclas();
    return r;
}

int main(void)
{
    Jogo j;
    jogo_inicializar(&j);
    if (!jogo_nova_partida(&j)) return 1;

    int a = -1, b = -1;
    for (int i = 0; i < j.qtd_kits; i++) {
        if (j.kits[i].tipo == KIT_A && a < 0) a = i;
        if (j.kits[i].tipo == KIT_B && b < 0) b = i;
    }

    j.entregador.pos = j.kits[a].pos_original;
    kits_atualizar_interacao(&j);
    CHECK(j.entregador.qtd_pilha == 0, "passar sobre o kit nao coleta");
    CHECK(apertar_espaco(&j) && j.kits[a].estado == KIT_TRANSPORTADO && j.pontos == 0,
          "espaco coleta sem dar pontos");
    j.entregador.pos = j.kits[b].pos_original;
    apertar_espaco(&j);
    CHECK(j.entregador.qtd_pilha == 2 && j.entregador.pilha[1] == b, "segundo kit vai para o topo");

    j.entregador.pos = (Pos){10, 10};
    j.mapa[10][10] = CEL_ABRIGO_A;
    CHECK(!apertar_espaco(&j) && j.entregador.qtd_pilha == 2 && j.pontos == 0 && j.vidas == 3,
          "topo incompativel nao entrega nem penaliza (LIFO)");
    j.mapa[10][10] = CEL_ABRIGO_B;
    CHECK(apertar_espaco(&j) && j.pontos == 100 && j.kits[b].estado == KIT_ENTREGUE,
          "entrega o topo e soma 100");
    j.mapa[10][10] = CEL_ABRIGO_A;
    CHECK(apertar_espaco(&j) && j.pontos == 200 && j.entregador.qtd_pilha == 0,
          "entrega o proximo da pilha");
    CHECK(!apertar_espaco(&j) && j.pontos == 200 && j.mensagem[0] != '\0', "carga vazia so avisa");

    int resto[4], n = 0;
    for (int i = 0; i < j.qtd_kits && n < 4; i++)
        if (j.kits[i].estado == KIT_NO_CHAO) resto[n++] = i;
    CHECK(n == 4, "ha quatro kits no chao para o teste de carga cheia");
    for (int i = 0; i < n; i++) {
        j.entregador.pos = j.kits[resto[i]].pos_original;
        apertar_espaco(&j);
    }
    CHECK(j.entregador.qtd_pilha == MAX_PILHA && j.kits[resto[3]].estado == KIT_NO_CHAO,
          "quarto kit e recusado");

    kits_devolver_transportados(&j);
    CHECK(j.entregador.qtd_pilha == 0 && j.kits[resto[0]].estado == KIT_NO_CHAO &&
          j.kits[a].estado == KIT_ENTREGUE, "devolve apenas os transportados");
    kits_resetar_todos(&j);
    CHECK(j.kits[a].estado == KIT_NO_CHAO && j.kits[b].estado == KIT_NO_CHAO, "reset devolve todos");

    jogo_destruir(&j);
    return resultado();
}

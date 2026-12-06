// pedro (testes da T9; nao precisam da raylib)

#include <stdio.h>
#include <string.h>

#include "portao.h"
#include "zumbi.h"
#include "jogo.h"

static int falhas = 0;

static void conferir(bool ok, const char *nome)
{
    printf("  [%s] %s\n", ok ? "OK" : "FALHOU", nome);
    if (!ok) {
        falhas++;
    }
}

int main(void)
{
    Jogo j;
    jogo_inicializar(&j);
    j.ativo = true;

    conferir(portoes_abertos(&j), "comeca aberto");
    portoes_atualizar(&j, 3.9f);
    conferir(portoes_abertos(&j), "aberto aos 3,9 s");
    portoes_atualizar(&j, 0.2f);
    conferir(!portoes_abertos(&j), "fechado aos 4,1 s");
    portoes_atualizar(&j, 4.0f);
    conferir(portoes_abertos(&j), "reabre aos 8,1 s");

    j.relogio_portoes = 0.0f;
    portoes_atualizar(&j, 20.0f);
    conferir(!portoes_abertos(&j), "quadro longo: aos 20 s esta fechado");

    j.ativo = false;
    j.relogio_portoes = 1.0f;
    portoes_atualizar(&j, 5.0f);
    conferir(j.relogio_portoes == 1.0f, "partida inativa nao avanca o ciclo");

    /* portao ocupado: da para sair, mas nao para voltar enquanto fechado */
    j.mapa = jogo_alocar_mapa();
    if (j.mapa == NULL) {
        return 1;
    }
    Pos portao = { 5, 5 };
    Pos vizinha = { 5, 6 };
    j.mapa[portao.linha][portao.coluna] = CEL_PORTAO;
    j.relogio_portoes = DURACAO_PORTAO;
    conferir(zumbi_celula_transitavel(&j, vizinha), "ocupante pode sair do portao fechado");
    conferir(!zumbi_celula_transitavel(&j, portao), "nao entra em portao fechado");

    jogo_destruir(&j);
    printf("\n%s (%d falha(s))\n", falhas == 0 ? "TODOS OS TESTES DA T9 PASSARAM"
                                               : "HA TESTES FALHANDO", falhas);
    return falhas != 0;
}

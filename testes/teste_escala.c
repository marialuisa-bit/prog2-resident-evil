/* Testes do redimensionamento proporcional da janela (T5, spec 2.5). */
#include "escala.h"
#include "tipos.h"
#include "util_teste.h"

static bool perto(float a, float b)
{
    float d = a - b;
    return d < 1.0f && d > -1.0f;
}

/* o retangulo fica dentro da area, centralizado e na proporcao 1600x880 */
static bool ajuste_correto(int largura, int altura)
{
    Rectangle r = escala_ajustar(largura, altura);
    return r.x >= 0.0f && r.y >= 0.0f &&
           r.x + r.width <= largura + 0.5f && r.y + r.height <= altura + 0.5f &&
           perto(2.0f * r.x + r.width, (float)largura) &&
           perto(2.0f * r.y + r.height, (float)altura) &&
           perto(r.width * ALTURA_JANELA / LARGURA_JANELA, r.height) &&
           (perto(r.width, (float)largura) || perto(r.height, (float)altura));
}

/* a janela inicial cabe no monitor, com a margem, e mantem a proporcao */
static bool janela_cabe(int largura_monitor, int altura_monitor)
{
    int l, a;
    escala_tamanho_inicial(largura_monitor, altura_monitor, &l, &a);
    return l <= largura_monitor && a <= altura_monitor - MARGEM_MONITOR &&
           perto((float)l * ALTURA_JANELA / LARGURA_JANELA, (float)a);
}

int main(void)
{
    Rectangle r = escala_ajustar(LARGURA_JANELA, ALTURA_JANELA);
    CHECK(r.x == 0 && r.y == 0 && r.width == LARGURA_JANELA && r.height == ALTURA_JANELA,
          "tamanho de referencia nao muda nada");
    r = escala_ajustar(800, 440);
    CHECK(r.width == 800 && r.height == 440, "metade do tamanho reduz pela metade");
    CHECK(ajuste_correto(1000, 880), "janela estreita: faixas em cima e embaixo");
    CHECK(ajuste_correto(1600, 600), "janela baixa: faixas dos lados");
    CHECK(ajuste_correto(1366, 768), "area 1366x768");
    CHECK(ajuste_correto(2560, 1440), "janela maior amplia sem distorcer");
    r = escala_ajustar(0, 0);
    CHECK(r.width == 0 && r.height == 0, "janela minimizada nao quebra");

    int l, a;
    escala_tamanho_inicial(1920, 1080, &l, &a);
    CHECK(l == LARGURA_JANELA && a == ALTURA_JANELA, "monitor 1920x1080 usa 1600x880");
    escala_tamanho_inicial(3840, 2160, &l, &a);
    CHECK(l == LARGURA_JANELA && a == ALTURA_JANELA, "monitor grande nao amplia ao abrir");
    CHECK(janela_cabe(1366, 768), "cabe em 1366x768");
    CHECK(janela_cabe(1280, 720), "cabe em 1280x720");
    CHECK(janela_cabe(1600, 900), "cabe em 1600x900");
    CHECK(janela_cabe(1024, 768), "cabe em 1024x768");
    escala_tamanho_inicial(0, 0, &l, &a);
    CHECK(l == LARGURA_JANELA && a == ALTURA_JANELA, "monitor desconhecido usa o padrao");

    return resultado();
}

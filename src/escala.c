// pedro (T5: redimensionamento proporcional da janela, spec 2.5)

#include "escala.h"
#include "tipos.h"

Rectangle escala_ajustar(int largura, int altura)
{
    if (largura <= 0 || altura <= 0) {          /* janela minimizada */
        return (Rectangle){ 0.0f, 0.0f, 0.0f, 0.0f };
    }

    /* a menor das duas escalas garante que largura E altura cabem */
    float escala_x = (float)largura / LARGURA_JANELA;
    float escala_y = (float)altura / ALTURA_JANELA;
    float escala = (escala_x < escala_y) ? escala_x : escala_y;

    float l = LARGURA_JANELA * escala;
    float a = ALTURA_JANELA * escala;

    return (Rectangle){ (largura - l) / 2.0f, (altura - a) / 2.0f, l, a };
}

void escala_tamanho_inicial(int largura_monitor, int altura_monitor,
                            int *largura, int *altura)
{
    *largura = LARGURA_JANELA;
    *altura = ALTURA_JANELA;

    int altura_util = altura_monitor - MARGEM_MONITOR;

    /* monitor desconhecido, ou grande o bastante: tamanho de referencia */
    if (largura_monitor <= 0 || altura_util <= 0 ||
        (largura_monitor >= LARGURA_JANELA && altura_util >= ALTURA_JANELA)) {
        return;
    }

    Rectangle r = escala_ajustar(largura_monitor, altura_util);
    *largura = (int)r.width;
    *altura = (int)r.height;
}

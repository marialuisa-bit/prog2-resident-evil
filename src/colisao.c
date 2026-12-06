// miguel (T10: deteccao de contato entre o entregador e os zumbis)

#include <stddef.h>

#include "colisao.h"

static bool mesma_pos(Pos a, Pos b)
{
    return a.linha == b.linha && a.coluna == b.coluna;
}

bool colisao_detectar_contato(const Jogo *j)
{
    if (j == NULL || !j->ativo || j->zumbis == NULL) {
        return false;
    }

    const Entregador *e = &j->entregador;

    for (int i = 0; i < j->qtd_zumbis; i++) {
        const Zumbi *z = &j->zumbis[i];

        /* 1) terminaram o quadro na mesma celula */
        if (mesma_pos(e->pos, z->pos)) {
            return true;
        }

        /* 2) trocaram de lugar no mesmo quadro */
        if (mesma_pos(e->pos, z->pos_anterior) && mesma_pos(e->pos_anterior, z->pos)) {
            return true;
        }
    }
    return false;
}

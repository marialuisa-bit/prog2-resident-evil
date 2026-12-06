// pedro (T5: redimensionamento proporcional da janela, spec 2.5)

#ifndef ESCALA_H
#define ESCALA_H

#include "raylib.h"   /* so os tipos: estas funcoes nao chamam a raylib */

/* espaco deixado livre no monitor para a barra de titulo e a barra de tarefas */
#define MARGEM_MONITOR 80

/* Maior retangulo com a proporcao da tela do jogo (1600x880) que cabe numa
   area 'largura' x 'altura', centralizado. As sobras viram faixas pretas. */
Rectangle escala_ajustar(int largura, int altura);

/* Tamanho inicial da janela num monitor: 1600x880 se couber; senao, reduzido
   proporcionalmente. A janela nunca eh ampliada ao abrir. */
void escala_tamanho_inicial(int largura_monitor, int altura_monitor,
                            int *largura, int *altura);

#endif

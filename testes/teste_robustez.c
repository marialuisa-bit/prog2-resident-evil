/* Robustez: saves corrompidos ao acaso e contagem de memoria.
   Precisa de -Wl,--wrap=malloc,--wrap=calloc,--wrap=free (ver Makefile). */
#include <stdlib.h>

#include "jogo.h"
#include "save.h"
#include "zumbi.h"
#include "fase.h"
#include "portao.h"
#include "util_teste.h"

#define ARQ "teste_robustez.bin"
#define TENTATIVAS 500

static long blocos = 0;   /* alocacoes ainda nao liberadas */

void *__real_malloc(size_t n);
void *__real_calloc(size_t a, size_t b);
void __real_free(void *p);

void *__wrap_malloc(size_t n) { void *p = __real_malloc(n); if (p) blocos++; return p; }
void *__wrap_calloc(size_t a, size_t b) { void *p = __real_calloc(a, b); if (p) blocos++; return p; }
void __wrap_free(void *p) { if (p) blocos--; __real_free(p); }

int main(void)
{
    static unsigned char original[65536];
    long no_inicio = blocos;   /* alocacoes da propria biblioteca C */
    srand(1);
    Jogo j;
    jogo_inicializar(&j);
    CHECK(jogo_nova_partida(&j) && jogo_salvar(&j, ARQ), "save de referencia gravado");

    FILE *f = fopen(ARQ, "rb");
    if (f == NULL) return 1;
    size_t n = fread(original, 1, sizeof(original), f);
    fclose(f);

    for (int t = 0; t < TENTATIVAS; t++) {
        size_t i = (size_t)rand() % n;
        unsigned char antigo = original[i];
        original[i] = (unsigned char)(rand() % 256);
        size_t tam = (t % 10 == 0) ? (size_t)rand() % n : n;
        f = fopen(ARQ, "wb");
        if (f == NULL) return 1;
        fwrite(original, 1, tam, f);
        fclose(f);

        if (getenv("VERBOSO")) { printf("  t=%d byte=%u valor=%u tam=%u\n", t, (unsigned)i, original[i], (unsigned)tam); fflush(stdout); }
        original[i] = antigo;

        if (jogo_carregar_save(&j, ARQ)) {   /* aceito: precisa continuar jogavel */
            portoes_atualizar(&j, 0.1f);
            zumbis_atualizar(&j, 0.6f);
            fase_kits_pendentes(&j);
        }
    }
    CHECK(true, "saves corrompidos nao travam o programa");

    jogo_destruir(&j);
    printf("  blocos sem liberar: %ld\n", blocos - no_inicio);
    CHECK(blocos == no_inicio, "sem vazamento de memoria");
    remove(ARQ);
    return resultado();
}

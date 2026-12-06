/* Substitui o teclado da raylib: o teste marca as teclas no vetor 'teclas'.
   Incluir em um unico arquivo .c por executavel (nao linkar com a raylib). */
#ifndef TECLADO_FALSO_H
#define TECLADO_FALSO_H

#include <string.h>
#include "raylib.h"

static int teclas[512];

bool IsKeyDown(int tecla)    { return teclas[tecla]; }
bool IsKeyPressed(int tecla) { return teclas[tecla]; }

static void soltar_teclas(void) { memset(teclas, 0, sizeof(teclas)); }

#endif

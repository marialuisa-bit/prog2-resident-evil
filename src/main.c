//malu mas temporatio só pra ter ctz que a biblioteca raylib ta funcionando e que a grade tem o tamanho certo

#include "raylib.h"
#include "tipos.h"

/* ESQUELETO PROVISORIO (T1): so abre a janela para confirmar que a raylib esta
   instalada e que a grade tem o tamanho certo. dps eu vou substituir este arquivo
   pelo laco principal de verdade. */
int main(void)
{
    InitWindow(LARGURA_JANELA, ALTURA_JANELA, "Resident Evil - Prog2 2026/2");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Resident Evil - esqueleto do projeto", 40, 40, 30, DARKGRAY);
        DrawText(TextFormat("Janela %dx%d | Grade %dx%d | Bloco %dpx",
                            LARGURA_JANELA, ALTURA_JANELA, LINHAS, COLUNAS, TAM_BLOCO),
                 40, 90, 20, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
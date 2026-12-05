//malu mas temporatio só pra ter ctz que a biblioteca raylib ta funcionando e que a grade tem o tamanho certo

#include "raylib.h"
#include "tipos.h"
#include "jogo.h"
#include "render.h"

/* ESQUELETO PROVISORIO (T1 + T4): carrega o mapa1.txt e desenha a tela parada.
   Sera substituido pelo laco principal de verdade (T5). */
int main(void)
{
    Jogo jogo;
    jogo_inicializar(&jogo);

    InitWindow(LARGURA_JANELA, ALTURA_JANELA, "Resident Evil - Prog2 2026/2");
    SetTargetFPS(60);

    jogo_nova_partida(&jogo);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        if (jogo.ativo) {
            render_jogo(&jogo);
        } else {
            DrawText(jogo.mensagem, 40, 40, 30, RAYWHITE);
        }
        EndDrawing();
    }

    jogo_destruir(&jogo);
    CloseWindow();
    return 0;
}

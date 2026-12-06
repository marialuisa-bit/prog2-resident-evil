#include "raylib.h"
#include "ranking_tela.h"
#include "tipos.h"

#define LARGURA_CAIXA  90
#define ALTURA_CAIXA   110
#define ESPACO_CAIXA   20

static void texto_centralizado(const char *texto, int y, int tamanho, Color cor)
{
    int x = (LARGURA_JANELA - MeasureText(texto, tamanho)) / 2;
    DrawText(texto, x, y, tamanho, cor);
}

void iniciais_iniciar(Iniciais *in)
{
    in->texto[0] = '\0';
    in->tamanho = 0;
    in->colocacao = 0;

    while (GetCharPressed() > 0) {
    }
}

ResultadoIniciais iniciais_atualizar(Iniciais *in)
{
    int ch = GetCharPressed();
    while (ch > 0) {
        if (ch >= 'a' && ch <= 'z') {
            ch = ch - 'a' + 'A';
        }
        if (ch >= 'A' && ch <= 'Z' && in->tamanho < INICIAIS_MAX) {
            in->texto[in->tamanho] = (char)ch;
            in->tamanho++;
            in->texto[in->tamanho] = '\0';
        }
        ch = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && in->tamanho > 0) {
        in->tamanho--;
        in->texto[in->tamanho] = '\0';
    }
    if (IsKeyPressed(KEY_ENTER) && in->tamanho > 0) {
        return INICIAIS_CONFIRMADO;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        return INICIAIS_PULADO;
    }
    return INICIAIS_DIGITANDO;
}

void iniciais_desenhar(const Iniciais *in, int pontos)
{
    texto_centralizado("VITORIA!", 120, 60, GREEN);
    texto_centralizado(TextFormat("Pontuacao final: %06d", pontos), 220, 30, RAYWHITE);
    texto_centralizado("Digite suas iniciais (ate 3 letras)", 320, 24, YELLOW);

    int largura_total = INICIAIS_MAX * LARGURA_CAIXA + (INICIAIS_MAX - 1) * ESPACO_CAIXA;
    int x0 = (LARGURA_JANELA - largura_total) / 2;

    for (int i = 0; i < INICIAIS_MAX; i++) {
        int x = x0 + i * (LARGURA_CAIXA + ESPACO_CAIXA);
        Color borda = (i == in->tamanho) ? YELLOW : GRAY;
        DrawRectangleLines(x, 400, LARGURA_CAIXA, ALTURA_CAIXA, borda);

        if (i < in->tamanho) {
            char letra[2] = { in->texto[i], '\0' };
            DrawText(letra, x + (LARGURA_CAIXA - MeasureText(letra, 80)) / 2, 415, 80, RAYWHITE);
        }
    }

    texto_centralizado("ENTER - confirmar    BACKSPACE - apagar    ESC - pular", 600, 20, GRAY);
}

void ranking_desenhar(const Ranking *r, int destaque, int y)
{
    int x = LARGURA_JANELA / 2 - 160;

    texto_centralizado("TOP 10", y, 30, YELLOW);
    y += 50;

    for (int i = 0; i < r->qtd; i++) {
        Color cor = (i + 1 == destaque) ? YELLOW : RAYWHITE;
        int linha_y = y + i * 36;

        DrawText(TextFormat("%2d.", i + 1), x, linha_y, 24, cor);
        DrawText(r->entradas[i].iniciais, x + 70, linha_y, 24, cor);
        DrawText(TextFormat("%06d", r->entradas[i].pontos), x + 200, linha_y, 24, cor);
    }
}

bool leaderboard_atualizar(void)
{
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_L);
}

void leaderboard_desenhar(const Ranking *r)
{
    texto_centralizado("LEADERBOARD", 30, 50, RED);

    if (r->qtd == 0) {
        texto_centralizado("Nenhuma pontuacao registrada ainda", 300, 24, GRAY);
    } else {
        ranking_desenhar(r, 0, 130);
    }

    texto_centralizado("ENTER, ESC ou L - voltar ao menu", ALTURA_JANELA - 38, 22, GRAY);
}
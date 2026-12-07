// tela "Como jogar" (controles, regras, velocidades e pontuacao)

#include "raylib.h"
#include "ajuda.h"
#include "tipos.h"

#define COL_ESQ   80
#define COL_DIR   840
#define TAM_TEXTO 20
#define ALTURA_LINHA 28

bool ajuda_atualizar(void)
{
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_H);
}

/* titulo da secao; devolve o y da primeira linha abaixo dele */
static int titulo(const char *texto, int x, int y)
{
    DrawText(texto, x, y, 26, YELLOW);
    DrawLine(x, y + 34, x + 700, y + 34, DARKGRAY);
    return y + 46;
}

/* uma linha de texto; devolve o y da proxima */
static int linha(const char *texto, int x, int y)
{
    DrawText(texto, x, y, TAM_TEXTO, RAYWHITE);
    return y + ALTURA_LINHA;
}

/* uma linha "tecla ....... descricao" */
static int tecla(const char *nome, const char *descricao, int x, int y)
{
    DrawText(nome, x, y, TAM_TEXTO, SKYBLUE);
    DrawText(descricao, x + 190, y, TAM_TEXTO, RAYWHITE);
    return y + ALTURA_LINHA;
}

/* quadrado colorido com letra, igual ao desenhado no mapa */
static void amostra(int x, int y, Color cor, const char *letra)
{
    DrawRectangle(x, y, 22, 22, cor);
    DrawText(letra, x + 6, y + 3, 16, BLACK);
}

void ajuda_desenhar(void)
{
    int tx = (LARGURA_JANELA - MeasureText("COMO JOGAR", 50)) / 2;
    DrawText("COMO JOGAR", tx, 30, 50, RED);

    /* ---- coluna da esquerda ---- */
    int y = titulo("Objetivo", COL_ESQ, 110);
    y = linha("Leve cada kit (a, b, c) ate o abrigo da mesma letra (A, B, C).", COL_ESQ, y);
    y = linha("Com todos os kits entregues, a saida S fica liberada.", COL_ESQ, y);
    y = linha("Chegue a ela sem carga e antes do tempo acabar.", COL_ESQ, y);
    y = linha("Fuja dos zumbis Z e cuidado com os portoes D.", COL_ESQ, y);

    y = titulo("Controles", COL_ESQ, y + 8);
    y = tecla("Setas ou WASD", "mover o entregador", COL_ESQ, y);
    y = tecla("ESPACO", "coletar o kit ou entregar no abrigo", COL_ESQ, y);
    y = tecla("TAB", "abrir o menu (o jogo pausa)", COL_ESQ, y);
    y = tecla("ENTER", "voltar ao menu na vitoria ou derrota", COL_ESQ, y);
    y = tecla("M (no menu)", "som ligado ou mutado", COL_ESQ, y);
    y = tecla("L (no menu)", "Leaderboard: os 10 melhores", COL_ESQ, y);
    y = linha("Com varias teclas: cima > baixo > esquerda > direita.", COL_ESQ, y);

    y = titulo("Coletar e entregar", COL_ESQ, y + 8);
    y = linha("Fique em cima do kit e aperte ESPACO para pegar.", COL_ESQ, y);
    y = linha("Cabem 3 kits, empilhados: so o do topo pode ser entregue.", COL_ESQ, y);
    y = linha("Fique em cima do abrigo e aperte ESPACO para entregar.", COL_ESQ, y);
    y = linha("O abrigo precisa ser do mesmo tipo que o kit do topo.", COL_ESQ, y);

    y = titulo("Extra: zumbis inteligentes (tecla I no menu)", COL_ESQ, y + 8);
    y = linha("Ligado, o zumbi que ve voce na mesma linha ou coluna, sem parede", COL_ESQ, y);
    linha("ou portao fechado no caminho, anda na sua direcao. Comeca desligado.", COL_ESQ, y);

    /* ---- coluna da direita ---- */
    y = titulo("Velocidade do entregador (depende da carga)", COL_DIR, 110);
    y = tecla("Sem kits", "4 blocos por segundo", COL_DIR, y);
    y = tecla("1 kit", "3 blocos por segundo", COL_DIR, y);
    y = tecla("2 kits", "2 blocos por segundo", COL_DIR, y);
    y = tecla("3 kits", "1 bloco por segundo", COL_DIR, y);

    y = titulo("Zumbis e portoes", COL_DIR, y + 14);
    y = linha("Zumbis andam 2 blocos por segundo em linha reta; ao bater", COL_DIR, y);
    y = linha("numa parede, sorteiam outra direcao. Esperam 0,5 s no inicio.", COL_DIR, y);
    y = linha("Portoes ficam 4 s abertos e 4 s fechados. Fechado, nao", COL_DIR, y);
    y = linha("da para entrar (sem dano). Quem esta nele ainda pode sair.", COL_DIR, y);

    y = titulo("Pontos, vidas e tempo", COL_DIR, y + 14);
    y = tecla("+100", "por kit entregue", COL_DIR, y);
    y = tecla("+ tempo", "1 ponto por segundo que sobrar ao sair", COL_DIR, y);
    y = tecla("-50 e -1 vida", "ao encostar em um zumbi", COL_DIR, y);
    y = linha("Voce tem 3 vidas. Ao encostar, os kits da carga voltam", COL_DIR, y);
    y = linha("ao chao e voce volta ao ponto de partida da fase.", COL_DIR, y);
    y = linha("Se o tempo acabar: perde 1 vida e a fase recomeca com", COL_DIR, y);
    y = linha("a pontuacao de quando voce entrou (sem os -50).", COL_DIR, y);

    y = titulo("Fases e ranking", COL_DIR, y + 14);
    y = linha("Ao sair, a proxima fase comeca. Zerou as vidas: derrota.", COL_DIR, y);
    y = linha("Zerou os mapas: vitoria! Digite ate 3 iniciais (ENTER confirma,", COL_DIR, y);
    y = linha("ESC pula) e a pontuacao entra no Top 10, que o menu mostra com L.", COL_DIR, y);

    /* legenda do mapa, na base da tela */
    int ly = 790;
    DrawText("Legenda:", COL_ESQ, ly, TAM_TEXTO, YELLOW);
    amostra(COL_ESQ + 110, ly - 2, (Color){ 255, 221, 87, 255 }, "P");
    DrawText("entregador", COL_ESQ + 140, ly, TAM_TEXTO, RAYWHITE);
    amostra(COL_ESQ + 290, ly - 2, (Color){ 140, 180, 70, 255 }, "Z");
    DrawText("zumbi", COL_ESQ + 320, ly, TAM_TEXTO, RAYWHITE);
    amostra(COL_ESQ + 420, ly - 2, (Color){ 72, 190, 232, 255 }, "a");
    DrawText("kit", COL_ESQ + 450, ly, TAM_TEXTO, RAYWHITE);
    amostra(COL_ESQ + 510, ly - 2, (Color){ 72, 190, 232, 255 }, "A");
    DrawText("abrigo", COL_ESQ + 540, ly, TAM_TEXTO, RAYWHITE);
    amostra(COL_ESQ + 110, ly + 28, (Color){ 175, 235, 225, 255 }, "D");
    DrawText("portao", COL_ESQ + 140, ly + 30, TAM_TEXTO, RAYWHITE);
    amostra(COL_ESQ + 290, ly + 28, (Color){ 160, 164, 170, 255 }, "S");
    DrawText("saida (verde quando liberada)", COL_ESQ + 320, ly + 30, TAM_TEXTO, RAYWHITE);

    const char *voltar = "ENTER, ESC ou H - voltar ao menu";
    DrawText(voltar, (LARGURA_JANELA - MeasureText(voltar, 22)) / 2, ALTURA_JANELA - 30, 22, GRAY);
}

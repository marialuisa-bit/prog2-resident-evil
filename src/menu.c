// miguel (T13: teclas e desenho do menu)

#include "raylib.h"
#include "menu.h"
#include "save.h"

ResultadoMenu menu_atualizar(Jogo *j, float dt)
{
    if (j->tempo_mensagem > 0.0f) {
        j->tempo_mensagem -= dt;
    }

    AcaoMenu acao = ACAO_NENHUMA;
    if (IsKeyPressed(KEY_N))      acao = ACAO_NOVO_JOGO;
    else if (IsKeyPressed(KEY_C)) acao = ACAO_CARREGAR;
    else if (IsKeyPressed(KEY_S)) acao = ACAO_SALVAR;
    else if (IsKeyPressed(KEY_V)) acao = ACAO_VOLTAR;
    else if (IsKeyPressed(KEY_Q)) acao = ACAO_SAIR;
    else if (IsKeyPressed(KEY_I)) acao = ACAO_ZUMBIS_INTELIGENTES;
    else if (IsKeyPressed(KEY_M)) acao = ACAO_SOM;

    return menu_executar(j, acao, SAVE_ARQUIVO);
}

static void texto_centralizado(const char *texto, int y, int tamanho, Color cor)
{
    int x = (LARGURA_JANELA - MeasureText(texto, tamanho)) / 2;
    DrawText(texto, x, y, tamanho, cor);
}

static void desenhar_opcao(const char *texto, int y, bool ligada)
{
    texto_centralizado(texto, y, 30, ligada ? RAYWHITE : GRAY);
}

void menu_desenhar(const Jogo *j)
{
    bool pode = menu_pode_salvar_voltar(j);

    texto_centralizado("RESIDENT EVIL", 120, 60, RED);

    desenhar_opcao("N - Novo jogo",      215, true);
    desenhar_opcao("C - Carregar jogo",  257, true);
    desenhar_opcao("S - Salvar jogo",    299, pode);
    desenhar_opcao("V - Voltar ao jogo", 341, pode);
    desenhar_opcao("H - Como jogar",     383, true);
    desenhar_opcao("L - Leaderboard",    425, true);
    desenhar_opcao(j->zumbis_inteligentes ? "I - Zumbis inteligentes: SIM" : "I - Zumbis inteligentes: NAO",
                   467, true);
    desenhar_opcao(j->som_mudo ? "M - Som: MUTADO" : "M - Som: LIGADO", 509, true);
    desenhar_opcao("Q - Sair",           551, true);

    texto_centralizado("Controles", 620, 24, YELLOW);
    texto_centralizado("Setas ou WASD: mover", 656, 20, RAYWHITE);
    texto_centralizado("ESPACO: coletar / entregar kit", 686, 20, RAYWHITE);
    texto_centralizado("TAB: abrir o menu durante o jogo", 716, 20, RAYWHITE);

    if (j->tempo_mensagem > 0.0f && j->mensagem[0] != '\0') {
        texto_centralizado(j->mensagem, 810, 24, YELLOW);
    }
}
// pedro (T5: laco principal e estados do jogo)

#include <stdlib.h>
#include <time.h>

#include "raylib.h"
#include "tipos.h"
#include "jogo.h"
#include "render.h"
#include "entregador.h"
#include "zumbi.h"
#include "kits.h"
#include "fase.h"
#include "colisao.h"
#include "portao.h"
#include "escala.h"
#include "menu.h"
#include "audio.h"
#include "ajuda.h"
#include "ranking.h"
#include "ranking_tela.h"

/* em qual tela o programa esta */
typedef enum {
    TELA_MENU,
    TELA_AJUDA,
    TELA_LEADERBOARD,
    TELA_JOGO,
    TELA_INICIAIS,
    TELA_VITORIA,
    TELA_DERROTA,
    TELA_SAIR
} Tela;

/* Uma atualizacao da partida. A ordem segue a spec 2.10 e 2.14.
   'dt' eh o tempo decorrido desde o quadro anterior (spec 2.1). */
static Tela atualizar_partida(Jogo *j, float dt)
{
    if (IsKeyPressed(KEY_TAB)) {
        return TELA_MENU;       /* nada eh simulado: o jogo fica pausado */
    }

    if (j->tempo_mensagem > 0.0f) {
        j->tempo_mensagem -= dt;
    }

    /* 1) portoes: antes dos movimentos (spec 2.10) */
    portoes_atualizar(j, dt);

    /* 2) movimentos */
    entregador_atualizar_movimento(j, dt);
    zumbis_atualizar(j, dt);

    /* 3) contato com zumbi (T10) */
    bool houve_contato = colisao_detectar_contato(j);

    /* 4) tempo esgotado e colisao: se acontecer, a atualizacao termina aqui */
    EventoFase evento = fase_resolver_eventos_iniciais(j, dt, houve_contato);
    if (evento == EVENTO_DERROTA) {
        return TELA_DERROTA;
    }
    if (evento != EVENTO_NENHUM) {
        return TELA_JOGO;
    }

    /* 5) coleta e entrega */
    kits_atualizar_interacao(j);

    /* 6) saida: pode concluir a fase ou a partida */
    switch (fase_verificar_evacuacao(j)) {
        case EVENTO_VITORIA:   return TELA_INICIAIS;
        case EVENTO_ERRO_MAPA: return TELA_MENU;
        default:               return TELA_JOGO;
    }
}

/* Menu completo (T13): N novo jogo, C carregar, S salvar, V voltar, Q sair. */
static Tela atualizar_menu(Jogo *j)
{
    if (IsKeyPressed(KEY_H)) {
        return TELA_AJUDA;      /* tela Como jogar; o jogo em andamento nao e afetado */
    }
    if (IsKeyPressed(KEY_L)) {
        return TELA_LEADERBOARD;
    }
    switch (menu_atualizar(j, GetFrameTime())) {
        case MENU_FECHAR: return TELA_JOGO;
        case MENU_SAIR:   return TELA_SAIR;
        default:          return TELA_MENU;
    }
}

/* Como jogar: ENTER, ESC ou H voltam ao menu */
static Tela atualizar_ajuda(void)
{
    return ajuda_atualizar() ? TELA_MENU : TELA_AJUDA;
}

static Tela atualizar_leaderboard(void)
{
    return leaderboard_atualizar() ? TELA_MENU : TELA_LEADERBOARD;
}

static Tela atualizar_iniciais(Jogo *j, Iniciais *in, Ranking *r)
{
    switch (iniciais_atualizar(in)) {
        case INICIAIS_CONFIRMADO:
            in->colocacao = ranking_inserir(r, in->texto, j->pontos);
            if (!ranking_salvar(r, RANKING_ARQUIVO)) {
                jogo_definir_mensagem(j, "Erro ao salvar o ranking");
            }
            return TELA_VITORIA;
        case INICIAIS_PULADO:
            in->colocacao = 0;
            return TELA_VITORIA;
        default:
            return TELA_INICIAIS;
    }
}

/* vitoria e derrota: ENTER volta ao menu */
static Tela atualizar_fim(Jogo *j, Tela atual)
{
    if (IsKeyPressed(KEY_ENTER)) {
        j->mensagem[0] = '\0';
        return TELA_MENU;
    }
    return atual;
}

static void escrever_centralizado(const char *texto, int y, int tamanho, Color cor)
{
    int x = (LARGURA_JANELA - MeasureText(texto, tamanho)) / 2;
    DrawText(texto, x, y, tamanho, cor);
}

static void desenhar_menu(const Jogo *j)
{
    menu_desenhar(j);
}

static void desenhar_fim(const Jogo *j, const char *titulo, Color cor)
{
    escrever_centralizado(titulo, 260, 60, cor);
    escrever_centralizado(j->mensagem, 360, 30, RAYWHITE);
    escrever_centralizado(TextFormat("Pontuacao final: %06d", j->pontos), 420, 30, RAYWHITE);
    escrever_centralizado("ENTER - voltar ao menu", 540, 20, GRAY);
}

static void desenhar_vitoria(const Jogo *j, const Ranking *r, const Iniciais *in)
{
    escrever_centralizado("VITORIA!", 50, 60, GREEN);
    escrever_centralizado(j->mensagem, 125, 24, RAYWHITE);
    escrever_centralizado(TextFormat("Pontuacao final: %06d", j->pontos), 165, 30, RAYWHITE);
    if (in->colocacao > 0) {
        escrever_centralizado(TextFormat("Sua colocacao: %d", in->colocacao), 210, 24, YELLOW);
    }
    ranking_desenhar(r, in->colocacao, 260);
    escrever_centralizado("ENTER - voltar ao menu", 800, 20, GRAY);
}

/* Desenha a tela atual em 'quadro' (sempre 1600x880) e depois mostra o quadro
   reduzido ou ampliado para o tamanho da janela, sem distorcer (spec 2.5). */
static void desenhar_tela(const Jogo *j, Tela tela, RenderTexture2D quadro,
                          const Ranking *r, const Iniciais *in)
{
    BeginTextureMode(quadro);
    ClearBackground(BLACK);
    switch (tela) {
        case TELA_MENU:        desenhar_menu(j);                 break;
        case TELA_AJUDA:       ajuda_desenhar();                 break;
        case TELA_LEADERBOARD: leaderboard_desenhar(r);          break;
        case TELA_JOGO:        render_jogo(j);                   break;
        case TELA_INICIAIS:    iniciais_desenhar(in, j->pontos); break;
        case TELA_VITORIA:     desenhar_vitoria(j, r, in);       break;
        case TELA_DERROTA:     desenhar_fim(j, "DERROTA", RED);  break;
        default:                                                 break;
    }
    EndTextureMode();

    /* altura negativa: a textura da raylib fica de cabeca para baixo */
    Rectangle origem = { 0.0f, 0.0f, (float)LARGURA_JANELA, -(float)ALTURA_JANELA };
    Rectangle destino = escala_ajustar(GetScreenWidth(), GetScreenHeight());

    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexturePro(quadro.texture, origem, destino, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    EndDrawing();
}

/* Abre a janela num tamanho que cabe no monitor, centralizada. */
static void abrir_janela(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(LARGURA_JANELA, ALTURA_JANELA, "Resident Evil - Prog2 2026/2");

    /* o tamanho do monitor so eh conhecido depois de InitWindow */
    int monitor = GetCurrentMonitor();
    int largura_monitor = GetMonitorWidth(monitor);
    int altura_monitor = GetMonitorHeight(monitor);
    int largura, altura;
    escala_tamanho_inicial(largura_monitor, altura_monitor, &largura, &altura);

    SetWindowMinSize(LARGURA_JANELA / 2, ALTURA_JANELA / 2);
    SetWindowSize(largura, altura);

    Vector2 canto = GetMonitorPosition(monitor);
    SetWindowPosition((int)canto.x + (largura_monitor - largura) / 2,
                      (int)canto.y + (altura_monitor - altura) / 2);
}

int main(void)
{
    Jogo jogo;
    jogo_inicializar(&jogo);
    srand((unsigned int)time(NULL));    /* uma unica vez (direcao dos zumbis) */

    abrir_janela();
    SetExitKey(KEY_NULL);               /* ESC nao fecha o jogo sem querer */
    SetTargetFPS(60);

    Audio audio;
    audio_iniciar(&audio);              /* depois de InitWindow; sem o arquivo, segue sem som */

    Ranking ranking;
    ranking_carregar(&ranking, RANKING_ARQUIVO);
    Iniciais iniciais;
    iniciais_iniciar(&iniciais);

    /* tudo eh desenhado aqui no tamanho de referencia (spec 2.5) */
    RenderTexture2D quadro = LoadRenderTexture(LARGURA_JANELA, ALTURA_JANELA);
    SetTextureFilter(quadro.texture, TEXTURE_FILTER_BILINEAR);   /* texto legivel reduzido */

    Tela tela = TELA_MENU;              /* o programa abre no menu (spec 2.15) */

    /* cada volta le o teclado, atualiza so a tela atual e desenha, sem esperas.
       Ao trocar de tela, a nova so le teclas no quadro seguinte. */
    while (tela != TELA_SAIR && !WindowShouldClose()) {
        switch (tela) {
            case TELA_MENU: tela = atualizar_menu(&jogo);                    break;
            case TELA_JOGO: {
                int pilha_antes = jogo.entregador.qtd_pilha;
                int vidas_antes = jogo.vidas;
                bool saida_antes = fase_saida_liberada(&jogo);
                tela = atualizar_partida(&jogo, GetFrameTime());
                if (tela == TELA_INICIAIS) {
                    iniciais_iniciar(&iniciais);
                }
                audio_eventos(&audio, pilha_antes, vidas_antes, &jogo);
                audio_eventos(&audio, pilha_antes, vidas_antes, saida_antes, &jogo);
                if (tela == TELA_VITORIA) {
                    audio_vitoria(&audio);
                }
                break;
            }
            case TELA_INICIAIS: tela = atualizar_iniciais(&jogo, &iniciais, &ranking); break;
            case TELA_LEADERBOARD: tela = atualizar_leaderboard();           break;
            case TELA_AJUDA: tela = atualizar_ajuda();                       break;
            default:        tela = atualizar_fim(&jogo, tela);               break;
        }
        desenhar_tela(&jogo, tela, quadro, &ranking, &iniciais);
        audio_musica(&audio, &jogo, tela == TELA_JOGO);
        audio_aplicar_mudo(&audio, &jogo);
        desenhar_tela(&jogo, tela, quadro);
    }

    UnloadRenderTexture(quadro);
    audio_encerrar(&audio);             /* antes de CloseWindow */
    jogo_destruir(&jogo);
    CloseWindow();
    return 0;
}
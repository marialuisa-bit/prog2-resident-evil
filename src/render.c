// pedro

#include <stddef.h>

#include "raylib.h"
#include "render.h"
#include "fase.h"

/* tamanhos dos elementos dentro do bloco de 40x40 */
#define LADO_KIT        20
#define LADO_ABRIGO     32
#define RAIO_PERSONAGEM 13
#define FONTE_CELULA    20

/* HUD: duas linhas de 40 px abaixo da grade */
#define HUD_Y           (LINHAS * TAM_BLOCO)
#define HUD_LINHA       40
#define FONTE_HUD       20
#define LARGURA_CARGA   34

/* cores (macros: nada de variavel global, spec 2.17) */
#define COR_PISO            (Color){ 230, 232, 235, 255 }
#define COR_GRADE           (Color){ 205, 208, 214, 255 }
#define COR_PAREDE          (Color){  52,  73,  96, 255 }
#define COR_KIT_A           (Color){  72, 190, 232, 255 }
#define COR_KIT_B           (Color){ 240, 173,  78, 255 }
#define COR_KIT_C           (Color){ 200, 150, 235, 255 }
#define COR_PORTAO_ABERTO   (Color){ 175, 235, 225, 255 }
#define COR_PORTAO_FECHADO  (Color){ 180,  60,  50, 255 }
#define COR_SAIDA_BLOQUEADA (Color){ 160, 164, 170, 255 }
#define COR_SAIDA_LIBERADA  (Color){  60, 200,  90, 255 }
#define COR_ENTREGADOR      (Color){ 255, 221,  87, 255 }
#define COR_ZUMBI           (Color){ 140, 180,  70, 255 }
#define COR_CONTORNO        (Color){  35,  40,  50, 255 }
#define COR_OCUPADO         (Color){ 230,  40,  40, 255 }
#define COR_HUD             (Color){  22,  32,  44, 255 }

static bool mesma_posicao(Pos a, Pos b)
{
    return a.linha == b.linha && a.coluna == b.coluna;
}

/* abrigos e saida mudam o contorno quando ha um personagem em cima */
static bool celula_ocupada(const Jogo *j, Pos p)
{
    if (mesma_posicao(j->entregador.pos, p)) {
        return true;
    }
    for (int i = 0; i < j->qtd_zumbis; i++) {
        if (mesma_posicao(j->zumbis[i].pos, p)) {
            return true;
        }
    }
    return false;
}

static bool portoes_abertos(const Jogo *j)
{
    return j->relogio_portoes < DURACAO_PORTAO;
}

static Color cor_do_kit(TipoKit tipo)
{
    switch (tipo) {
        case KIT_A: return COR_KIT_A;
        case KIT_B: return COR_KIT_B;
        default:    return COR_KIT_C;
    }
}

/* retangulo de lado 'lado' centralizado no bloco da posicao p */
static Rectangle quadrado_no_bloco(Pos p, int lado)
{
    int margem = (TAM_BLOCO - lado) / 2;
    return (Rectangle){ (float)(p.coluna * TAM_BLOCO + margem),
                        (float)(p.linha * TAM_BLOCO + margem),
                        (float)lado, (float)lado };
}

static void desenhar_letra(const char *letra, Rectangle area, Color cor)
{
    int largura = MeasureText(letra, FONTE_CELULA);
    DrawText(letra,
             (int)(area.x + (area.width - largura) / 2),
             (int)(area.y + (area.height - FONTE_CELULA) / 2),
             FONTE_CELULA, cor);
}

/* quadrado preenchido, com contorno e letra no meio (kits, abrigos, saida) */
static void desenhar_quadrado(Rectangle area, Color cor, const char *letra)
{
    DrawRectangleRec(area, cor);
    DrawRectangleLinesEx(area, 2, COR_CONTORNO);
    desenhar_letra(letra, area, COR_CONTORNO);
}

static void desenhar_abrigo(const Jogo *j, Pos p, TipoKit tipo, const char *letra)
{
    Rectangle area = quadrado_no_bloco(p, LADO_ABRIGO);
    desenhar_quadrado(area, cor_do_kit(tipo), letra);
    if (celula_ocupada(j, p)) {
        DrawRectangleLinesEx(quadrado_no_bloco(p, TAM_BLOCO), 4, COR_OCUPADO);
    }
}

static void desenhar_portao(Pos p, bool aberto)
{
    Rectangle area = quadrado_no_bloco(p, LADO_ABRIGO);
    if (aberto) {
        DrawRectangleRec(area, COR_PORTAO_ABERTO);
        DrawRectangleLinesEx(area, 2, COR_CONTORNO);
        desenhar_letra("D", area, COR_CONTORNO);
    } else {
        /* fechado: ocupa o bloco inteiro, com barras */
        Rectangle bloco = quadrado_no_bloco(p, TAM_BLOCO);
        DrawRectangleRec(bloco, COR_PORTAO_FECHADO);
        for (int x = 5; x < TAM_BLOCO; x += 10) {
            DrawRectangle((int)bloco.x + x, (int)bloco.y, 3, TAM_BLOCO, COR_CONTORNO);
        }
        DrawRectangleLinesEx(bloco, 3, COR_CONTORNO);
    }
}

static void desenhar_saida(const Jogo *j, Pos p)
{
    bool liberada = fase_saida_liberada(j);
    Rectangle area = quadrado_no_bloco(p, LADO_ABRIGO);
    desenhar_quadrado(area, liberada ? COR_SAIDA_LIBERADA : COR_SAIDA_BLOQUEADA, "S");
    if (celula_ocupada(j, p)) {
        DrawRectangleLinesEx(quadrado_no_bloco(p, TAM_BLOCO), 4, COR_OCUPADO);
    }
}

static void desenhar_terreno(const Jogo *j)
{
    bool aberto = portoes_abertos(j);

    for (int l = 0; l < LINHAS; l++) {
        for (int c = 0; c < COLUNAS; c++) {
            Pos p = { l, c };
            int x = c * TAM_BLOCO;
            int y = l * TAM_BLOCO;

            if (j->mapa[l][c] == CEL_PAREDE) {
                DrawRectangle(x, y, TAM_BLOCO, TAM_BLOCO, COR_PAREDE);
                continue;
            }

            DrawRectangle(x, y, TAM_BLOCO, TAM_BLOCO, COR_PISO);
            DrawRectangleLines(x, y, TAM_BLOCO, TAM_BLOCO, COR_GRADE);

            switch (j->mapa[l][c]) {
                case CEL_ABRIGO_A: desenhar_abrigo(j, p, KIT_A, "A"); break;
                case CEL_ABRIGO_B: desenhar_abrigo(j, p, KIT_B, "B"); break;
                case CEL_ABRIGO_C: desenhar_abrigo(j, p, KIT_C, "C"); break;
                case CEL_PORTAO:   desenhar_portao(p, aberto);        break;
                case CEL_SAIDA:    desenhar_saida(j, p);              break;
                default:                                              break;
            }
        }
    }
}

static const char *letra_minuscula(TipoKit tipo)
{
    switch (tipo) {
        case KIT_A: return "a";
        case KIT_B: return "b";
        default:    return "c";
    }
}

static const char *letra_maiuscula(TipoKit tipo)
{
    switch (tipo) {
        case KIT_A: return "A";
        case KIT_B: return "B";
        default:    return "C";
    }
}

static void desenhar_kits(const Jogo *j)
{
    for (int i = 0; i < j->qtd_kits; i++) {
        const Kit *k = &j->kits[i];
        if (k->estado == KIT_NO_CHAO) {
            desenhar_quadrado(quadrado_no_bloco(k->pos_original, LADO_KIT),
                              cor_do_kit(k->tipo), letra_minuscula(k->tipo));
        }
    }
}

static void desenhar_personagem(Pos p, Color cor, const char *letra)
{
    int x = p.coluna * TAM_BLOCO + TAM_BLOCO / 2;
    int y = p.linha * TAM_BLOCO + TAM_BLOCO / 2;

    DrawCircle(x, y, RAIO_PERSONAGEM, cor);
    DrawCircleLines(x, y, RAIO_PERSONAGEM, COR_CONTORNO);
    desenhar_letra(letra, quadrado_no_bloco(p, TAM_BLOCO), COR_CONTORNO);
}

/* escreve um texto do HUD e devolve o x logo depois dele */
static int escrever_hud(const char *texto, int x, int linha, Color cor)
{
    int y = HUD_Y + linha * HUD_LINHA + (HUD_LINHA - FONTE_HUD) / 2;
    DrawText(texto, x, y, FONTE_HUD, cor);
    return x + MeasureText(texto, FONTE_HUD);
}

/* carga da base (esquerda) para o topo (direita), com o topo destacado */
static int desenhar_carga(const Jogo *j, int x)
{
    const Entregador *e = &j->entregador;
    int y = HUD_Y + HUD_LINHA + 4;

    x = escrever_hud("CARGA (base > topo):", x, 1, RAYWHITE) + 12;

    for (int i = 0; i < MAX_PILHA; i++) {
        Rectangle area = { (float)x, (float)y, LARGURA_CARGA, HUD_LINHA - 8 };
        int id = (i < e->qtd_pilha) ? e->pilha[i] : -1;

        if (id >= 0 && id < j->qtd_kits) {
            TipoKit tipo = j->kits[id].tipo;
            DrawRectangleRec(area, cor_do_kit(tipo));
            desenhar_letra(letra_maiuscula(tipo), area, COR_CONTORNO);
        } else {
            DrawRectangleLinesEx(area, 1, GRAY);   /* vaga livre */
        }
        if (i == e->qtd_pilha - 1) {
            DrawRectangleLinesEx(area, 4, YELLOW); /* topo da pilha */
        }
        x += LARGURA_CARGA + 6;
    }

    return escrever_hud(TextFormat("(%d/%d)", e->qtd_pilha, MAX_PILHA), x + 4, 1, RAYWHITE);
}

static void desenhar_hud(const Jogo *j)
{
    int segundos = fase_segundos_exibidos(j);
    int x = 20;

    DrawRectangle(0, HUD_Y, LARGURA_JANELA, ALTURA_HUD, COR_HUD);

    /* linha 1 */
    x = escrever_hud(TextFormat("VIDAS %d", j->vidas), x, 0, RAYWHITE) + 40;
    x = escrever_hud(TextFormat("PONTOS %06d", j->pontos), x, 0, RAYWHITE) + 40;
    x = escrever_hud(TextFormat("FASE %d", j->numero_fase), x, 0, RAYWHITE) + 40;
    x = escrever_hud(TextFormat("TEMPO %02d:%02d", segundos / 60, segundos % 60),
                     x, 0, RAYWHITE) + 40;
    escrever_hud(TextFormat("KITS PENDENTES %d", fase_kits_pendentes(j)), x, 0, RAYWHITE);

    /* linha 2 */
    x = desenhar_carga(j, 20) + 40;
    x = escrever_hud(portoes_abertos(j) ? "PORTOES: abertos" : "PORTOES: fechados",
                     x, 1, LIGHTGRAY) + 40;
    escrever_hud("TAB: menu   ESPACO: coletar / entregar", x, 1, LIGHTGRAY);

    /* aviso temporario: na linha 1, alinhado a direita */
    if (j->tempo_mensagem > 0.0f && j->mensagem[0] != '\0') {
        int largura = MeasureText(j->mensagem, FONTE_HUD);
        escrever_hud(j->mensagem, LARGURA_JANELA - largura - 20, 0, YELLOW);
    }
}

void render_jogo(const Jogo *j)
{
    if (j == NULL || j->mapa == NULL) {
        return;
    }

    desenhar_terreno(j);
    desenhar_kits(j);

    for (int i = 0; i < j->qtd_zumbis; i++) {
        desenhar_personagem(j->zumbis[i].pos, COR_ZUMBI, "Z");
    }
    desenhar_personagem(j->entregador.pos, COR_ENTREGADOR, "P");

    desenhar_hud(j);
}

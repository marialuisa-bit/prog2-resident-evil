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
#define COR_ZUMBI           (Color){ 150, 190, 130, 255 }
#define COR_ZUMBI_ESCURO    (Color){  96, 130,  84, 255 }
#define COR_ZUMBI_OLHO      (Color){ 235,  50,  40, 255 }
#define COR_ZUMBI_PALETO    (Color){ 120, 100,  75, 255 }
#define COR_ZUMBI_CALCA     (Color){  70,  72,  96, 255 }
#define COR_METAL           (Color){ 120, 128, 140, 255 }
#define COR_PEDRA           (Color){ 150, 154, 164, 255 }
#define COR_PEDRA_CLARA     (Color){ 190, 194, 202, 255 }
#define COR_PEDRA_ESCURA    (Color){ 100, 104, 116, 255 }
#define COR_FERRO           (Color){  78,  84,  98, 255 }
#define COR_FERRO_CLARO     (Color){ 140, 148, 164, 255 }
#define COR_FERRO_ESCURO    (Color){  44,  48,  60, 255 }
#define COR_PISO_PORTAO     (Color){ 205, 232, 214, 255 }
#define COR_METAL_ESCURO    (Color){  70,  76,  88, 255 }
#define COR_AVISO           (Color){ 245, 200,  40, 255 }
#define COR_LUZ_VERDE       (Color){  70, 220, 110, 255 }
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

/* pilar de pedra com tampa e brilho, na coluna x */
static void desenhar_pilar(int x, int y)
{
    DrawRectangle(x, y + 3, 7, TAM_BLOCO - 6, COR_PEDRA);
    DrawRectangle(x + 1, y + 3, 2, TAM_BLOCO - 6, COR_PEDRA_CLARA);       /* brilho */
    DrawRectangle(x - 1, y, 9, 4, COR_PEDRA_ESCURA);                      /* tampa */
    DrawRectangle(x - 1, y + TAM_BLOCO - 4, 9, 4, COR_PEDRA_ESCURA);     /* base */
    DrawRectangleLines(x, y + 3, 7, TAM_BLOCO - 6, COR_CONTORNO);
}

/* barra de ferro vertical, com ponta de lanca em cima quando 'ponta' */
static void desenhar_barra(int x, int y, int altura, bool ponta)
{
    DrawRectangle(x, y, 3, altura, COR_FERRO);
    DrawRectangle(x, y, 1, altura, COR_FERRO_CLARO);
    if (ponta) {
        DrawTriangle((Vector2){ (float)(x - 1), (float)y },
                     (Vector2){ (float)(x + 1.5f), (float)(y - 5) },
                     (Vector2){ (float)(x + 4), (float)y }, COR_FERRO_CLARO);
    }
}

/* portao aberto: grade levantada no alto, passagem livre iluminada de verde.
   portao fechado: grade de ferro com pontas, travessas e cadeado, ocupando o bloco. */
static void desenhar_portao(Pos p, bool aberto)
{
    Rectangle bloco = quadrado_no_bloco(p, TAM_BLOCO);
    int x = (int)bloco.x;
    int y = (int)bloco.y;

    DrawRectangle(x, y, TAM_BLOCO, TAM_BLOCO, COR_FERRO_ESCURO);          /* fundo */

    if (aberto) {
        DrawRectangle(x + 8, y + 12, TAM_BLOCO - 16, TAM_BLOCO - 12, COR_PISO_PORTAO);
        DrawRectangle(x + 8, y + TAM_BLOCO - 5, TAM_BLOCO - 16, 3, COR_LUZ_VERDE);
        for (int i = 0; i < 4; i++) {                                    /* grade recolhida */
            desenhar_barra(x + 10 + i * 6, y + 4, 8, true);
        }
        DrawRectangle(x + 8, y + 3, TAM_BLOCO - 16, 3, COR_FERRO);
    } else {
        for (int i = 0; i < 5; i++) {
            desenhar_barra(x + 9 + i * 5, y + 7, TAM_BLOCO - 10, true);
        }
        DrawRectangle(x + 8, y + 14, TAM_BLOCO - 16, 3, COR_FERRO);       /* travessas */
        DrawRectangle(x + 8, y + 27, TAM_BLOCO - 16, 3, COR_FERRO);
        DrawRectangle(x + TAM_BLOCO / 2 - 5, y + 18, 10, 8, COR_AVISO);   /* cadeado */
        DrawRectangleLines(x + TAM_BLOCO / 2 - 5, y + 18, 10, 8, COR_CONTORNO);
        DrawCircleLines(x + TAM_BLOCO / 2, y + 18, 4, COR_CONTORNO);      /* argola */
        DrawCircle(x + TAM_BLOCO / 2, y + 22, 1, COR_CONTORNO);
        DrawCircle(x + TAM_BLOCO / 2, y + 3, 2, COR_ZUMBI_OLHO);          /* luz vermelha */
        for (int i = 0; i < TAM_BLOCO; i += 8) {                          /* faixas de aviso */
            DrawRectangle(x + i, y + TAM_BLOCO - 3, 4, 3, COR_AVISO);
        }
    }

    desenhar_pilar(x, y);
    desenhar_pilar(x + TAM_BLOCO - 7, y);
    DrawRectangleLinesEx(bloco, 1, COR_CONTORNO);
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

/* zumbi de desenho animado, de pe: cabeca grande, olhos esbugalhados, boca com dentes,
   paleto rasgado com gravata e bracos esticados para onde ele anda. Olha para a direita
   quando anda para a direita e para a esquerda nos outros casos. As pernas alternam. */
static void desenhar_zumbi(const Zumbi *z)
{
    int cx = z->pos.coluna * TAM_BLOCO + TAM_BLOCO / 2;
    int cy = z->pos.linha * TAM_BLOCO + TAM_BLOCO / 2;
    int s = (z->dir == DIR_DIREITA) ? 1 : -1;
    int passo = ((int)(GetTime() * 5.0)) % 2;       /* 0 ou 1: alterna as pernas */

    /* pernas */
    DrawRectangle(cx - 6, cy + 9, 5, 9 - passo * 2, COR_ZUMBI_CALCA);
    DrawRectangle(cx + 1, cy + 9, 5, 7 + passo * 2, COR_ZUMBI_CALCA);
    DrawRectangle(cx - 7 + s, cy + 17 - passo * 2, 6, 3, COR_CONTORNO);        /* sapatos */
    DrawRectangle(cx + 1 + s, cy + 15 + passo * 2, 6, 3, COR_CONTORNO);

    /* braco de tras, depois o corpo, depois o braco da frente */
    DrawRectangle(cx + s * 4 - (s < 0 ? 12 : 0), cy - 1, 12, 4, COR_ZUMBI_ESCURO);
    DrawRectangle(cx - 7, cy - 2, 14, 13, COR_ZUMBI_PALETO);
    DrawRectangleLines(cx - 7, cy - 2, 14, 13, COR_CONTORNO);
    DrawTriangle((Vector2){ (float)(cx - 3), (float)(cy + 11) },                 /* barra rasgada */
                 (Vector2){ (float)(cx), (float)(cy + 7) },
                 (Vector2){ (float)(cx + 3), (float)(cy + 11) }, COR_ZUMBI_CALCA);
    DrawRectangle(cx - 1, cy - 1, 3, 9, COR_ZUMBI_OLHO);                         /* gravata */
    DrawRectangle(cx + s * 5 - (s < 0 ? 14 : 0), cy - 3, 14, 4, COR_ZUMBI);
    DrawCircle(cx + s * 19, cy - 1, 3, COR_ZUMBI);                              /* mao */
    DrawRectangleLines(cx + s * 5 - (s < 0 ? 14 : 0), cy - 3, 14, 4, COR_CONTORNO);

    /* cabeca */
    int hy = cy - 9;
    DrawCircle(cx, hy, 10, COR_ZUMBI);
    DrawCircleLines(cx, hy, 10, COR_CONTORNO);
    DrawLine(cx - 4, hy - 10, cx - 6, hy - 15, COR_CONTORNO);                   /* cabelo */
    DrawLine(cx, hy - 10, cx, hy - 16, COR_CONTORNO);
    DrawLine(cx + 4, hy - 10, cx + 6, hy - 15, COR_CONTORNO);

    /* olhos esbugalhados, um maior que o outro */
    DrawCircle(cx + s * 1, hy - 2, 4, WHITE);
    DrawCircle(cx + s * 7, hy - 2, 3, WHITE);
    DrawCircleLines(cx + s * 1, hy - 2, 4, COR_CONTORNO);
    DrawCircleLines(cx + s * 7, hy - 2, 3, COR_CONTORNO);
    DrawCircle(cx + s * 3, hy - 2, 1, COR_CONTORNO);
    DrawCircle(cx + s * 8, hy - 2, 1, COR_CONTORNO);

    /* boca com dentes */
    DrawRectangle(cx + s * 2 - 4, hy + 4, 9, 4, COR_CONTORNO);
    DrawRectangle(cx + s * 2 - 3, hy + 4, 2, 2, WHITE);
    DrawRectangle(cx + s * 2 + 1, hy + 4, 2, 2, WHITE);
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
        desenhar_zumbi(&j->zumbis[i]);
    }
    desenhar_personagem(j->entregador.pos, COR_ENTREGADOR, "P");

    desenhar_hud(j);
}

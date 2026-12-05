// thales (Pessoa A - T6: Movimento do entregador)
#include <stddef.h>
#include "raylib.h"
#include "entregador.h"

/* Helper interno: retorna true se os portoes estao na metade aberta do ciclo.
   Conforme tipos.h e spec 2.10: relogio_portoes vai de 0 a 2*DURACAO_PORTAO;
   valores menores que DURACAO_PORTAO (4.0 s) significam portoes abertos. */
static bool portoes_estao_abertos(const Jogo *j)
{
    return j->relogio_portoes < DURACAO_PORTAO;
}

float entregador_intervalo_passo(int qtd_pilha)
{
    /* Tabela 2 da especificacao (secao 2.6) */
    switch (qtd_pilha) {
        case 0:
            return 0.25f;   /* 4 blocos/s */
        case 1:
            return 0.33f;   /* 3 blocos/s */
        case 2:
            return 0.50f;   /* 2 blocos/s */
        default:
            return 1.00f;   /* 3 kits (carga maxima): 1 bloco/s */
    }
}

bool entregador_celula_transitavel(const Jogo *j, Pos destino)
{
    if (j == NULL || j->mapa == NULL) {
        return false;
    }

    /* 1. Verifica limites da grade 20x40 */
    if (destino.linha < 0 || destino.linha >= LINHAS ||
        destino.coluna < 0 || destino.coluna >= COLUNAS) {
        return false;
    }

    /* 2. Consulta o terreno na celula de destino */
    Celula cel = j->mapa[destino.linha][destino.coluna];

    if (cel == CEL_PAREDE) {
        return false;
    }

    if (cel == CEL_PORTAO && !portoes_estao_abertos(j)) {
        return false;
    }

    /* Piso livre, abrigos (A/B/C), saida (S) e portao aberto sao transitaveis.
       Kits e zumbis ficam em vetores separados e nao bloqueiam o terreno. */
    return true;
}

/* Helper interno: le o teclado via raylib e calcula o deslocamento (d_linha, d_col).
   Adota prioridade fixa (Cima > Baixo > Esquerda > Direita) quando mais de uma
   tecla direcional e pressionada simultaneamente (spec 2.6 - documentar no README).
   Retorna false se nenhuma tecla de direcao estiver pressionada. */
static bool ler_direcao_teclado(int *d_linha, int *d_coluna)
{
    *d_linha = 0;
    *d_coluna = 0;

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
        *d_linha = -1;
        return true;
    }
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
        *d_linha = 1;
        return true;
    }
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
        *d_coluna = -1;
        return true;
    }
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
        *d_coluna = 1;
        return true;
    }

    return false;
}

bool entregador_atualizar_movimento(Jogo *j, float dt)
{
    if (j == NULL || !j->ativo) {
        return false;
    }

    /* 1. Registra a posicao anterior no inicio da atualizacao (spec 2.11).
          Essencial para detectar troca de celula (cruzamento de aresta) com zumbi
          mesmo nos frames em que o entregador nao se move. */
    j->entregador.pos_anterior = j->entregador.pos;

    /* 2. Acumula o tempo decorrido desde o ultimo passo bem-sucedido (spec 2.1 e 2.6).
          Quando o entregador fica parado, tempo_desde_passo continua crescendo,
          garantindo que o primeiro movimento apos a espera seja imediato. */
    j->entregador.tempo_desde_passo += dt;

    /* 3. Verifica se alguma tecla WASD ou Seta esta pressionada */
    int d_linha = 0;
    int d_coluna = 0;
    if (!ler_direcao_teclado(&d_linha, &d_coluna)) {
        return false;
    }

    /* 4. Verifica se o intervalo minimo exigido pela carga atual ja passou */
    float intervalo_necessario = entregador_intervalo_passo(j->entregador.qtd_pilha);
    if (j->entregador.tempo_desde_passo < intervalo_necessario) {
        return false;
    }

    /* 5. Calcula o destino e testa se a celula e transitavel */
    Pos destino = {
        j->entregador.pos.linha + d_linha,
        j->entregador.pos.coluna + d_coluna
    };

    if (!entregador_celula_transitavel(j, destino)) {
        /* Tentativa bloqueada nao altera a posicao nem zera o temporizador (spec 2.6) */
        return false;
    }

    /* 6. Executa o passo discreto e reinicia o cronometro de movimento */
    j->entregador.pos = destino;
    j->entregador.tempo_desde_passo = 0.0f;
    return true;
}
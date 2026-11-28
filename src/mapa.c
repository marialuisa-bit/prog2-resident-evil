// thales

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mapa.h"
#include "jogo.h"

/* Tamanho maximo do buffer de leitura de cada linha do arquivo texto.
   Comporta os 40 caracteres da grade + '\r' + '\n' + '\0' com folga. */
#define TAM_LINHA_ARQUIVO 128

/* Helper interno (static: visivel apenas dentro de mapa.c).
   Converte um caractere do arquivo texto para o tipo de Celula correspondente.
   Personagens ('P', 'Z') e kits ('a', 'b', 'c') retornam CEL_LIVRE pois sao
   entidades dinamicas separadas do terreno (spec 2.2 e dica da secao 4). */
static bool caractere_para_celula(char ch, Celula *saida)
{
    switch (ch) {
        case ' ':
        case 'P':
        case 'Z':
        case 'a':
        case 'b':
        case 'c':
            *saida = CEL_LIVRE;
            return true;
        case '#':
            *saida = CEL_PAREDE;
            return true;
        case 'A':
            *saida = CEL_ABRIGO_A;
            return true;
        case 'B':
            *saida = CEL_ABRIGO_B;
            return true;
        case 'C':
            *saida = CEL_ABRIGO_C;
            return true;
        case 'D':
            *saida = CEL_PORTAO;
            return true;
        case 'S':
            *saida = CEL_SAIDA;
            return true;
        default:
            /* Caractere invalido fora da Tabela 1 da especificacao */
            return false;
    }
}

/* Helper interno: verifica se o caractere representa um kit e devolve seu TipoKit. */
static bool caractere_eh_kit(char ch, TipoKit *tipo_saida)
{
    switch (ch) {
        case 'a':
            *tipo_saida = KIT_A;
            return true;
        case 'b':
            *tipo_saida = KIT_B;
            return true;
        case 'c':
            *tipo_saida = KIT_C;
            return true;
        default:
            return false;
    }
}

/* Helper interno: consome quebras de linha (\r e \n) ao final de uma linha lida
   com fgets, preservando TODOS os espacos em branco da grade (spec 2.2). */
static void remover_quebra_linha(char *linha)
{
    size_t len = strlen(linha);
    while (len > 0 && (linha[len - 1] == '\n' || linha[len - 1] == '\r')) {
        linha[len - 1] = '\0';
        len--;
    }
}

bool mapa_carregar(Jogo *j, const char *caminho)
{
    if (j == NULL || caminho == NULL) {
        return false;
    }

    FILE *arq = fopen(caminho, "r");
    if (arq == NULL) {
        return false;
    }

    /* 1. Leitura do tempo limite (primeira linha do arquivo, spec 2.2) */
    char buffer[TAM_LINHA_ARQUIVO];
    if (fgets(buffer, sizeof(buffer), arq) == NULL) {
        fclose(arq);
        return false;
    }

    char *fim_num = NULL;
    long tempo_lido = strtol(buffer, &fim_num, 10);
    /* Garante que havia um numero inteiro positivo valido na primeira linha */
    if (fim_num == buffer || tempo_lido <= 0) {
        fclose(arq);
        return false;
    }

    /* 2. Validação da grade e contagem de entidades */
    char grade_tmp[LINHAS][COLUNAS];
    int total_kits = 0;
    int total_zumbis = 0;
    int total_entregadores = 0;

    for (int l = 0; l < LINHAS; l++) {
        if (fgets(buffer, sizeof(buffer), arq) == NULL) {
            fclose(arq);
            return false;
        }
        remover_quebra_linha(buffer);

        /* Cada linha do mapa deve ter exatamente 40 caracteres (spec 2.2) */
        if (strlen(buffer) != COLUNAS) {
            fclose(arq);
            return false;
        }

        for (int c = 0; c < COLUNAS; c++) {
            char ch = buffer[c];
            Celula cel_teste;

            /* Valida se o caractere pertence a Tabela 1 */
            if (!caractere_para_celula(ch, &cel_teste)) {
                fclose(arq);
                return false;
            }

            grade_tmp[l][c] = ch;

            if (ch == 'P') {
                total_entregadores++;
            } else if (ch == 'Z') {
                total_zumbis++;
            } else if (ch == 'a' || ch == 'b' || ch == 'c') {
                total_kits++;
            }
        }
    }

    fclose(arq);

    /* Sanidade basica conforme spec 2.2: exatamente 1 entregador e pelo menos
       1 kit de cada tipo (logo >= 3 kits) e >= 1 zumbi. */
    if (total_entregadores != 1 || total_kits < 3 || total_zumbis < 1 ||
        total_kits > MAX_ENTIDADES || total_zumbis > MAX_ENTIDADES) {
        return false;
    }

    /* 3. Alocacao dinamica da matriz do mapa e dos vetores de entidades (spec 2.17) */
    j->mapa = jogo_alocar_mapa();
    if (j->mapa == NULL) {
        return false;
    }

    j->kits = calloc((size_t)total_kits, sizeof(Kit));
    if (j->kits == NULL) {
        jogo_liberar_fase(j);
        return false;
    }

    j->zumbis = calloc((size_t)total_zumbis, sizeof(Zumbi));
    if (j->zumbis == NULL) {
        jogo_liberar_fase(j);
        return false;
    }

    /* 4. Preenchimento do estado do jogo a partir da grade validada */
    j->tempo_limite = (float)tempo_lido;
    j->qtd_kits = total_kits;
    j->qtd_zumbis = total_zumbis;

    int idx_kit = 0;
    int idx_zumbi = 0;

    for (int l = 0; l < LINHAS; l++) {
        for (int c = 0; c < COLUNAS; c++) {
            char ch = grade_tmp[l][c];

            /* Preenche terreno (kits e personagens viram CEL_LIVRE) */
            caractere_para_celula(ch, &j->mapa[l][c]);

            if (ch == 'P') {
                j->entregador.pos = (Pos){l, c};
                j->entregador.pos_anterior = (Pos){l, c};
                j->entregador.pos_inicial = (Pos){l, c};
            } else if (ch == 'Z') {
                j->zumbis[idx_zumbi].pos = (Pos){l, c};
                j->zumbis[idx_zumbi].pos_anterior = (Pos){l, c};
                j->zumbis[idx_zumbi].pos_inicial = (Pos){l, c};
                j->zumbis[idx_zumbi].dir = DIR_NENHUMA;
                j->zumbis[idx_zumbi].tempo_desde_passo = 0.0f;
                idx_zumbi++;
            } else {
                TipoKit tipo;
                if (caractere_eh_kit(ch, &tipo)) {
                    j->kits[idx_kit].id = idx_kit;
                    j->kits[idx_kit].tipo = tipo;
                    j->kits[idx_kit].pos_original = (Pos){l, c};
                    j->kits[idx_kit].estado = KIT_NO_CHAO;
                    idx_kit++;
                }
            }
        }
    }

    return true;
}
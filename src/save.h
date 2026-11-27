//malu

#ifndef SAVE_H
#define SAVE_H

#include "tipos.h"

#define SAVE_ARQUIVO     "save.bin"
#define SAVE_ASSINATURA  "RESEVIL"   /* 7 letras + '\0' = 8 bytes */
#define SAVE_VERSAO      1u

/* FORMATO DO ARQUIVO (T14 escreve, T15 le; os dois seguem esta ordem):
 *   1) CabecalhoSave                          (1 struct)
 *   2) Entregador                             (1 struct, sem ponteiros)
 *   3) mapa: LINHAS x COLUNAS Celula, linha por linha (mapa[0], mapa[1], ...)
 *   4) kits:   qtd_kits   x Kit
 *   5) zumbis: qtd_zumbis x Zumbi
 * Nenhum ponteiro e gravado: o carregamento reconstroi as estruturas.
 */
typedef struct {
    char         assinatura[8];
    unsigned int versao;
    int          numero_fase;
    int          vidas;
    int          pontos;
    int          pontos_entrada_fase;
    float        tempo_limite;
    float        tempo_restante;
    float        relogio_portoes;
    int          qtd_kits;
    int          qtd_zumbis;
} CabecalhoSave;

/* T14 (pessoa D): grava *j em 'caminho'. Retorna false se qualquer escrita falhar. */
bool jogo_salvar(const Jogo *j, const char *caminho);

/* T15 (vou fzr dps): le 'caminho' e substitui a partida em *j.
   Se falhar por qualquer motivo, retorna false e *j fica intacto
   (apenas a mensagem do HUD muda). */
bool jogo_carregar_save(Jogo *j, const char *caminho);

#endif
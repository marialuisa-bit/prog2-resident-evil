// miguel (T13: menu completo)

#ifndef MENU_H
#define MENU_H

#include <stdbool.h>
#include "tipos.h"

/* Opcoes do menu (README: N novo jogo, C carregar, S salvar, V voltar, Q sair). */
typedef enum {
    ACAO_NENHUMA,
    ACAO_NOVO_JOGO,
    ACAO_CARREGAR,
    ACAO_SALVAR,
    ACAO_VOLTAR,
    ACAO_SAIR,
    ACAO_ZUMBIS_INTELIGENTES,   /* extra opcional (spec secao 3): liga ou desliga a perseguicao */
    ACAO_SOM                   /* liga ou desliga o som (mutado ou nao) */
} AcaoMenu;

/* O que o laco principal deve fazer depois de chamar o menu. */
typedef enum {
    MENU_CONTINUA,  /* o menu continua aberto */
    MENU_FECHAR,    /* ir para o jogo (ha partida ativa) */
    MENU_SAIR       /* encerrar o programa */
} ResultadoMenu;

/* ---- Parte sem raylib (menu_acoes.c) ---- */

/* Salvar e Voltar so existem quando ha partida ativa. */
bool menu_pode_salvar_voltar(const Jogo *j);

/* Executa uma opcao do menu usando as funcoes de jogo.h e save.h.
   - NOVO_JOGO: jogo_nova_partida. Se falhar, a partida atual continua e o menu fica aberto.
   - CARREGAR: jogo_carregar_save(caminho_save). Se falhar, a partida atual continua.
   - SALVAR: jogo_salvar(caminho_save); avisa "Jogo salvo" ou o erro.
   - VOLTAR: ir para o jogo (so se houver partida ativa).
   - SAIR: pede para encerrar o programa.
   - ZUMBIS_INTELIGENTES: liga ou desliga os zumbis que perseguem (extra). O menu continua aberto.
   - SOM: alterna entre som ligado e mutado. O menu continua aberto.
   Os avisos vao para j->mensagem (jogo_definir_mensagem). */
ResultadoMenu menu_executar(Jogo *j, AcaoMenu acao, const char *caminho_save);

/* ---- Parte com raylib (menu.c) ---- */

/* Chamar uma vez por quadro enquanto o menu estiver aberto. Le as teclas N, C, S, V e Q,
   executa a opcao com SAVE_ARQUIVO e desconta 'dt' do tempo do aviso na tela. */
ResultadoMenu menu_atualizar(Jogo *j, float dt);

/* Desenha o menu (chamar dentro do quadro, com o fundo ja limpo). So le o estado. */
void menu_desenhar(const Jogo *j);

#endif

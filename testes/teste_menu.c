/* Testes da T13: acoes do menu (sem raylib). As teclas e o desenho nao sao testados
   aqui: sao conferidos rodando o jogo. Rodar na raiz do projeto (precisa dos mapas): make teste */
#include <stdio.h>
#include <string.h>

#include "jogo.h"
#include "menu.h"
#include "save.h"
#include "util_teste.h"

#define ARQ "teste_menu.bin"

static bool arquivo_existe(const char *caminho)
{
    FILE *f = fopen(caminho, "rb");
    if (f == NULL) return false;
    fclose(f);
    return true;
}

int main(void)
{
    printf("Testes da T13 (menu)\n");
    remove(ARQ);

    Jogo jogo;
    jogo_inicializar(&jogo);

    printf("1) Menu sem partida (ao abrir o programa)\n");
    CHECK(!menu_pode_salvar_voltar(&jogo), "Salvar e Voltar desligados sem partida");
    CHECK(menu_executar(&jogo, ACAO_SALVAR, ARQ) == MENU_CONTINUA, "Salvar sem partida: menu continua aberto");
    CHECK(!arquivo_existe(ARQ), "Salvar sem partida nao cria arquivo");
    CHECK(strcmp(jogo.mensagem, "Nao ha partida para salvar") == 0, "Salvar sem partida avisa no menu");
    CHECK(menu_executar(&jogo, ACAO_VOLTAR, ARQ) == MENU_CONTINUA, "Voltar sem partida: menu continua aberto");
    CHECK(menu_executar(&jogo, ACAO_CARREGAR, ARQ) == MENU_CONTINUA, "Carregar sem arquivo: menu continua aberto");
    CHECK(strcmp(jogo.mensagem, "Nenhum salvamento encontrado") == 0, "Carregar sem arquivo avisa que nao ha save");
    CHECK(!jogo.ativo, "Nada disso criou partida");
    CHECK(menu_executar(&jogo, ACAO_NENHUMA, ARQ) == MENU_CONTINUA, "Nenhuma tecla: nada acontece");

    printf("2) Novo jogo\n");
    CHECK(menu_executar(&jogo, ACAO_NOVO_JOGO, ARQ) == MENU_FECHAR, "Novo jogo vai para o jogo");
    CHECK(jogo.ativo && jogo.numero_fase == 1 && jogo.vidas == VIDAS_INICIAIS && jogo.pontos == 0,
          "Partida nova: fase 1, vidas iniciais, 0 pontos");
    CHECK(menu_pode_salvar_voltar(&jogo), "Com partida, Salvar e Voltar ligados");

    printf("3) Voltar e Sair\n");
    CHECK(menu_executar(&jogo, ACAO_VOLTAR, ARQ) == MENU_FECHAR, "Voltar vai para o jogo");
    CHECK(jogo.ativo && jogo.vidas == VIDAS_INICIAIS, "Voltar nao mexe na partida");
    CHECK(menu_executar(&jogo, ACAO_SAIR, ARQ) == MENU_SAIR, "Sair pede para encerrar o programa");

    printf("4) Salvar e Carregar\n");
    jogo.pontos = 300;
    jogo.vidas = 2;
    CHECK(menu_executar(&jogo, ACAO_SALVAR, ARQ) == MENU_CONTINUA, "Salvar: menu continua aberto");
    CHECK(arquivo_existe(ARQ), "Salvar cria o arquivo");
    CHECK(strcmp(jogo.mensagem, "Jogo salvo") == 0, "Salvar avisa 'Jogo salvo'");

    jogo.pontos = 0;
    jogo.vidas = 1;
    CHECK(menu_executar(&jogo, ACAO_CARREGAR, ARQ) == MENU_CONTINUA, "Carregar: menu continua aberto");
    CHECK(jogo.ativo && jogo.pontos == 300 && jogo.vidas == 2, "Carregar restaura pontos e vidas do save");

    printf("5) Falha ao salvar nao derruba nada\n");
    CHECK(menu_executar(&jogo, ACAO_SALVAR, "pasta_que_nao_existe/s.bin") == MENU_CONTINUA,
          "Salvar em caminho impossivel: menu continua aberto");
    CHECK(strcmp(jogo.mensagem, "Erro ao salvar o jogo") == 0, "Avisa o erro ao salvar");
    CHECK(jogo.ativo && jogo.pontos == 300, "A partida continua intacta");

    printf("6) Save corrompido mantem a partida atual\n");
    FILE *f = fopen(ARQ, "wb");
    if (f != NULL) { fputs("isto nao eh um save", f); fclose(f); }
    CHECK(menu_executar(&jogo, ACAO_CARREGAR, ARQ) == MENU_CONTINUA, "Carregar save invalido: menu continua aberto");
    CHECK(jogo.ativo && jogo.pontos == 300 && jogo.vidas == 2, "A partida atual continua intacta");

    printf("7) Novo jogo no meio de uma partida recomeca do zero\n");
    CHECK(menu_executar(&jogo, ACAO_NOVO_JOGO, ARQ) == MENU_FECHAR, "Novo jogo com partida em andamento");
    CHECK(jogo.pontos == 0 && jogo.vidas == VIDAS_INICIAIS && jogo.numero_fase == 1, "Pontos, vidas e fase reiniciados");

    printf("8) Depois de uma derrota (partida inativa) Salvar e Voltar desligam de novo\n");
    jogo.ativo = false;
    CHECK(!menu_pode_salvar_voltar(&jogo), "Sem partida ativa: Salvar e Voltar desligados");
    CHECK(menu_executar(&jogo, ACAO_VOLTAR, ARQ) == MENU_CONTINUA, "Voltar sem partida ativa eh ignorado");
    CHECK(menu_executar(&jogo, ACAO_NOVO_JOGO, ARQ) == MENU_FECHAR, "Novo jogo recomeca");

    printf("9) Zumbis inteligentes: liga e desliga, e a opcao sobrevive a novo jogo e a carregar\n");
    CHECK(!jogo.zumbis_inteligentes, "Comeca desligado");
    CHECK(menu_executar(&jogo, ACAO_ZUMBIS_INTELIGENTES, ARQ) == MENU_CONTINUA && jogo.zumbis_inteligentes,
          "I liga e o menu continua aberto");
    CHECK(strcmp(jogo.mensagem, "Zumbis inteligentes: LIGADOS") == 0, "Avisa que ligou");
    menu_executar(&jogo, ACAO_NOVO_JOGO, ARQ);
    CHECK(jogo.zumbis_inteligentes, "Novo jogo mantem a opcao");
    menu_executar(&jogo, ACAO_SALVAR, ARQ);
    menu_executar(&jogo, ACAO_CARREGAR, ARQ);
    CHECK(jogo.zumbis_inteligentes, "Carregar mantem a opcao");
    menu_executar(&jogo, ACAO_ZUMBIS_INTELIGENTES, ARQ);
    CHECK(!jogo.zumbis_inteligentes && strcmp(jogo.mensagem, "Zumbis inteligentes: desligados") == 0,
          "I de novo desliga");

    printf("10) Som: liga e desliga (mutado), e a opcao sobrevive a novo jogo e a carregar\n");
    CHECK(!jogo.som_mudo, "Comeca com som ligado");
    CHECK(menu_executar(&jogo, ACAO_SOM, ARQ) == MENU_CONTINUA && jogo.som_mudo, "M muta e o menu continua aberto");
    CHECK(strcmp(jogo.mensagem, "Som mutado") == 0, "Avisa que mutou");
    menu_executar(&jogo, ACAO_NOVO_JOGO, ARQ);
    CHECK(jogo.som_mudo, "Novo jogo mantem o som mutado");
    menu_executar(&jogo, ACAO_SALVAR, ARQ);
    menu_executar(&jogo, ACAO_CARREGAR, ARQ);
    CHECK(jogo.som_mudo, "Carregar mantem o som mutado");
    menu_executar(&jogo, ACAO_SOM, ARQ);
    CHECK(!jogo.som_mudo && strcmp(jogo.mensagem, "Som ligado") == 0, "M de novo liga o som");

    jogo_destruir(&jogo);
    CHECK(jogo.mapa == NULL && jogo.kits == NULL && jogo.zumbis == NULL, "Memoria liberada no fim");
    remove(ARQ);

    return resultado();
}

// miguel (T13: acoes do menu. Sem raylib, para poder ser testado em make teste)

#include "menu.h"
#include "jogo.h"
#include "save.h"

bool menu_pode_salvar_voltar(const Jogo *j)
{
    return j->ativo;
}

ResultadoMenu menu_executar(Jogo *j, AcaoMenu acao, const char *caminho_save)
{
    switch (acao) {
    case ACAO_NOVO_JOGO:
        /* Se falhar, jogo_nova_partida deixa a partida atual intacta e avisa o erro. */
        return jogo_nova_partida(j) ? MENU_FECHAR : MENU_CONTINUA;

    case ACAO_CARREGAR:
        /* Se falhar, jogo_carregar_save deixa a partida atual intacta e avisa o erro. */
                jogo_carregar_save(j, caminho_save);
       		 return MENU_CONTINUA;

    case ACAO_SALVAR:
        if (!menu_pode_salvar_voltar(j)) {
            jogo_definir_mensagem(j, "Nao ha partida para salvar");
            return MENU_CONTINUA;
        }
        if (jogo_salvar(j, caminho_save)) {
            jogo_definir_mensagem(j, "Jogo salvo");
        } else {
            jogo_definir_mensagem(j, "Erro ao salvar o jogo");
        }
        return MENU_CONTINUA;

    case ACAO_VOLTAR:
        if (!menu_pode_salvar_voltar(j)) {
            jogo_definir_mensagem(j, "Nao ha partida para voltar");
            return MENU_CONTINUA;
        }
        return MENU_FECHAR;

    case ACAO_SAIR:
        return MENU_SAIR;

    case ACAO_ZUMBIS_INTELIGENTES:
        j->zumbis_inteligentes = !j->zumbis_inteligentes;
        jogo_definir_mensagem(j, j->zumbis_inteligentes ? "Zumbis inteligentes: LIGADOS"
                                                        : "Zumbis inteligentes: desligados");
        return MENU_CONTINUA;

    case ACAO_SOM:
        j->som_mudo = !j->som_mudo;
        jogo_definir_mensagem(j, j->som_mudo ? "Som mutado" : "Som ligado");
        return MENU_CONTINUA;

    case ACAO_NENHUMA:
    default:
        return MENU_CONTINUA;
    }
}

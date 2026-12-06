// miguel (T14: salvamento em arquivo binario)

#include <stdio.h>
#include <string.h>

#include "save.h"

/* Confere se a partida pode ser salva e se o arquivo gerado sera aceito por
   jogo_carregar_save (mesmos limites que carregar.c exige). */
static bool partida_salvavel(const Jogo *j)
{
    if (j == NULL || !j->ativo) {
        return false;
    }
    if (j->mapa == NULL || j->kits == NULL || j->zumbis == NULL) {
        return false;
    }
    if (j->qtd_kits < 1 || j->qtd_kits > MAX_ENTIDADES ||
        j->qtd_zumbis < 1 || j->qtd_zumbis > MAX_ENTIDADES) {
        return false;
    }
    return true;
}

/* Escreve o save inteiro em 'f', na ordem descrita em save.h.
   Retorna true se todas as escritas deram certo. */
static bool escrever_save(const Jogo *j, FILE *f)
{
    CabecalhoSave cab;
    memset(&cab, 0, sizeof(cab));
    strcpy(cab.assinatura, SAVE_ASSINATURA);   /* "RESEVIL" + '\0' = 8 bytes */
    cab.versao = SAVE_VERSAO;
    cab.numero_fase = j->numero_fase;
    cab.vidas = j->vidas;
    cab.pontos = j->pontos;
    cab.pontos_entrada_fase = j->pontos_entrada_fase;
    cab.tempo_limite = j->tempo_limite;
    cab.tempo_restante = j->tempo_restante;
    cab.relogio_portoes = j->relogio_portoes;
    cab.qtd_kits = j->qtd_kits;
    cab.qtd_zumbis = j->qtd_zumbis;

    if (fwrite(&cab, sizeof(cab), 1, f) != 1) {
        return false;
    }
    if (fwrite(&j->entregador, sizeof(Entregador), 1, f) != 1) {
        return false;
    }
    for (int i = 0; i < LINHAS; i++) {
        if (fwrite(j->mapa[i], sizeof(Celula), COLUNAS, f) != COLUNAS) {
            return false;
        }
    }
    if (fwrite(j->kits, sizeof(Kit), (size_t)j->qtd_kits, f) != (size_t)j->qtd_kits) {
        return false;
    }
    if (fwrite(j->zumbis, sizeof(Zumbi), (size_t)j->qtd_zumbis, f) != (size_t)j->qtd_zumbis) {
        return false;
    }
    return true;
}

bool jogo_salvar(const Jogo *j, const char *caminho)
{
    if (caminho == NULL || !partida_salvavel(j)) {
        return false;
    }

    FILE *f = fopen(caminho, "wb");
    if (f == NULL) {
        return false;
    }
    bool ok = escrever_save(j, f);
    if (fclose(f) != 0) {      /* fclose descarrega o buffer: pode falhar aqui */
        ok = false;
    }
    return ok;
}

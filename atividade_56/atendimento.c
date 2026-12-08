#include <stdio.h>
#include "atendimento.h"

int concluir_atendimento(Fila *fila, Pilha *pilha, int id_acao, Jogador *atendido) {
    Jogador jogador;
    Acao acao;

    /* 1. Consulta o primeiro sem remover; fila vazia encerra sem mudar nada. */
    if (!peek_fila(fila, &jogador)) {
        return 0;
    }

    /* 2. Monta o registro do atendimento concluido. */
    acao.id = id_acao;
    snprintf(acao.descricao, sizeof(acao.descricao),
             "Atendeu jogador %d: %s", jogador.id, jogador.nome);

    /*
     * 3. Empilha ANTES de remover: se faltar memoria aqui, o jogador ainda
     * esta na fila e nada foi perdido.
     */
    if (!push(pilha, acao)) {
        return -1;
    }

    /* 4. So agora ocorre o dequeue. A fila nao esta vazia, entao nao falha. */
    if (!remover_fila(fila, NULL)) {
        pop(pilha, NULL); /* defesa: desfaz o registro se algo inesperado ocorrer */
        return 0;
    }

    if (atendido != NULL) {
        *atendido = jogador;
    }
    return 1;
}

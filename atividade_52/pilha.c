#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

void inicializar_pilha(Pilha *pilha) {
    /* Pilha vazia: nao existe nenhum no. */
    pilha->topo = NULL;
}

int push(Pilha *pilha, Acao acao) {
    /* 1. Aloca o novo no. */
    No *novo = malloc(sizeof(No));

    /* Sem memoria: a pilha continua como estava. */
    if (novo == NULL) {
        return 0;
    }

    /* 2. Guarda os dados no no. */
    novo->acao = acao;

    /* 3. O novo no aponta para o antigo topo (NULL se estava vazia). */
    novo->proximo = pilha->topo;

    /* 4. O novo no passa a ser o topo. */
    pilha->topo = novo;

    return 1;
}

int pop(Pilha *pilha, Acao *removida) {
    /* Pilha vazia: avisa o chamador pelo retorno 0. */
    if (pilha->topo == NULL) {
        return 0;
    }

    /* 1. Guarda o endereco do no que vai sair. */
    No *antigo = pilha->topo;

    /* 2. Copia a acao antes de liberar a memoria. */
    if (removida != NULL) {
        *removida = antigo->acao;
    }

    /* 3. O topo passa a ser o no de baixo. */
    pilha->topo = antigo->proximo;

    /* 4. Libera o no removido. */
    free(antigo);

    return 1;
}

void exibir_pilha(const Pilha *pilha) {
    if (pilha->topo == NULL) {
        printf("(pilha vazia)\n");
        return;
    }

    /* Percorre com um ponteiro auxiliar: pilha->topo nao muda. */
    const No *atual = pilha->topo;

    while (atual != NULL) {
        printf("[%d] %s\n", atual->acao.id, atual->acao.descricao);
        atual = atual->proximo;
    }
}

void liberar_pilha(Pilha *pilha) {
    /* Repete o pop ate ele avisar que a pilha esvaziou. */
    while (pop(pilha, NULL)) {
    }
}

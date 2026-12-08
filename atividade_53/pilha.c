#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

void inicializar_pilha(Pilha *pilha) {
    /* Pilha vazia: nao existe nenhum no. */
    pilha->topo = NULL;
}

int esta_vazia(const Pilha *pilha) {
    /* Unico lugar do programa que decide se a pilha esta vazia. */
    return pilha == NULL || pilha->topo == NULL;
}

int peek(const Pilha *pilha, Acao *destino) {
    /* Falha (0) sem tocar em destino se nao ha o que consultar. */
    if (destino == NULL || esta_vazia(pilha)) {
        return 0;
    }

    /* Apenas le o topo: nenhum ponteiro da pilha e alterado. */
    *destino = pilha->topo->acao;
    return 1;
}

int tamanho_pilha(const Pilha *pilha) {
    int total = 0;

    if (pilha == NULL) {
        return 0;
    }

    /* Ponteiro auxiliar: pilha->topo nao muda. */
    for (const No *atual = pilha->topo; atual != NULL; atual = atual->proximo) {
        total++;
    }
    return total;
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
    if (esta_vazia(pilha)) {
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
    if (esta_vazia(pilha)) {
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

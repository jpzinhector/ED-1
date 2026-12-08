#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

void inicializar_fila(Fila *fila) {
    /* Fila vazia: nenhuma das duas pontas aponta para no. */
    fila->inicio = NULL;
    fila->fim = NULL;
}

int esta_vazia_fila(const Fila *fila) {
    /* Unico lugar que decide se a fila esta vazia. */
    return fila == NULL || fila->inicio == NULL;
}

int peek_fila(const Fila *fila, Jogador *destino) {
    /* Falha (0) sem tocar em destino se nao ha o que consultar. */
    if (destino == NULL || esta_vazia_fila(fila)) {
        return 0;
    }

    /* Apenas le o primeiro no: inicio e fim nao sao modificados. */
    *destino = fila->inicio->jogador;
    return 1;
}

int inserir_fila(Fila *fila, Jogador jogador) {
    NoFila *novo;

    if (fila == NULL) {
        return 0;
    }

    /* 1. Aloca o novo no. */
    novo = malloc(sizeof(NoFila));
    if (novo == NULL) {
        return 0; /* sem memoria: a fila continua como estava */
    }

    /* 2. Guarda os dados; o novo no sera o ultimo, entao nao aponta para ninguem. */
    novo->jogador = jogador;
    novo->proximo = NULL;

    if (esta_vazia_fila(fila)) {
        /* Fila vazia -> um elemento: o mesmo no e inicio e fim. */
        fila->inicio = novo;
    } else {
        /* Fila com elementos: o antigo ultimo passa a apontar para o novo. */
        fila->fim->proximo = novo;
    }

    /* 3. O novo no e sempre o novo fim. */
    fila->fim = novo;
    return 1;
}

int remover_fila(Fila *fila, Jogador *removido) {
    NoFila *antigo;

    /* Fila vazia: avisa o chamador pelo retorno 0. */
    if (esta_vazia_fila(fila)) {
        return 0;
    }

    /* 1. Guarda o no inicial e copia os dados antes de liberar. */
    antigo = fila->inicio;
    if (removido != NULL) {
        *removido = antigo->jogador;
    }

    /* 2. O inicio avanca para o proximo no. */
    fila->inicio = antigo->proximo;

    /* 3. Se era o ultimo elemento, o fim tambem precisa virar NULL. */
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }

    /* 4. Libera o no removido. */
    free(antigo);
    return 1;
}

void exibir_fila(const Fila *fila) {
    if (esta_vazia_fila(fila)) {
        printf("(fila vazia)\n");
        return;
    }

    /* Ponteiro auxiliar: inicio e fim nao mudam. */
    for (const NoFila *atual = fila->inicio; atual != NULL; atual = atual->proximo) {
        printf("[%d] %s\n", atual->jogador.id, atual->jogador.nome);
    }
}

int tamanho_fila(const Fila *fila) {
    int total = 0;

    if (fila == NULL) {
        return 0;
    }
    for (const NoFila *atual = fila->inicio; atual != NULL; atual = atual->proximo) {
        total++;
    }
    return total;
}

void liberar_fila(Fila *fila) {
    /* Repete a remocao ate a fila esvaziar (inicio e fim ficam NULL). */
    while (remover_fila(fila, NULL)) {
    }
}

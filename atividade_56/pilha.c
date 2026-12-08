#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void inverter_pilha(Pilha *pilha) {
    No *anterior = NULL;
    No *atual;

    if (pilha == NULL) {
        return;
    }
    atual = pilha->topo;

    /* Cada no passa a apontar para o que estava acima dele. */
    while (atual != NULL) {
        No *seguinte = atual->proximo; /* guarda antes de perder o elo */
        atual->proximo = anterior;
        anterior = atual;
        atual = seguinte;
    }

    /* O ultimo no visitado (antiga base) e o novo topo. */
    pilha->topo = anterior;
}

int salvar_pilha(const Pilha *pilha, const char *caminho) {
    FILE *arquivo;
    Acao copia;
    int ok = 1;

    if (pilha == NULL || caminho == NULL) {
        return 0;
    }

    arquivo = fopen(caminho, "wb");
    if (arquivo == NULL) {
        return 0;
    }

    /* Grava so o campo acao de cada no: o ponteiro proximo nunca vai para o arquivo. */
    for (const No *atual = pilha->topo; atual != NULL && ok; atual = atual->proximo) {
        /*
         * Copia zerada: os bytes depois do fim do texto nao entram no arquivo
         * com lixo de memoria, e o arquivo fica sempre igual para a mesma pilha.
         */
        memset(&copia, 0, sizeof(copia));
        copia.id = atual->acao.id;
        strncpy(copia.descricao, atual->acao.descricao, TAM_DESCRICAO - 1);

        if (fwrite(&copia, sizeof(Acao), 1, arquivo) != 1) {
            ok = 0;
        }
    }

    /* fclose tambem pode falhar (descarga do buffer). */
    if (fclose(arquivo) != 0) {
        ok = 0;
    }
    return ok;
}

int carregar_pilha(Pilha *pilha, const char *caminho) {
    FILE *arquivo;
    Pilha lida;
    Acao acao;
    int erro = 0;

    if (pilha == NULL || caminho == NULL) {
        return -1;
    }

    arquivo = fopen(caminho, "rb");
    if (arquivo == NULL) {
        return 0; /* arquivo inexistente: a pilha segue como estava */
    }

    /* Pilha temporaria: so substitui a original se a leitura terminar bem. */
    inicializar_pilha(&lida);

    /* Le ate a ultima leitura completa; registro cortado no fim e descartado. */
    while (fread(&acao, sizeof(Acao), 1, arquivo) == 1) {
        acao.descricao[TAM_DESCRICAO - 1] = '\0'; /* protege contra arquivo corrompido */
        if (!push(&lida, acao)) {
            erro = 1;
            break;
        }
    }
    if (ferror(arquivo)) {
        erro = 1;
    }
    fclose(arquivo);

    if (erro) {
        liberar_pilha(&lida);
        return -1;
    }

    /*
     * Cada push coloca a acao lida no topo. O arquivo esta em ordem topo->base,
     * entao a primeira acao lida (o topo original) ficou na base: a pilha ficou
     * invertida. Inverter de novo restaura a ordem do salvamento.
     */
    inverter_pilha(&lida);

    liberar_pilha(pilha);
    pilha->topo = lida.topo;
    return 1;
}

void liberar_pilha(Pilha *pilha) {
    /* Repete o pop ate ele avisar que a pilha esvaziou. */
    while (pop(pilha, NULL)) {
    }
}

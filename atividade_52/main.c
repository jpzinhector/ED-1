#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pilha.h"

/* Confere uma condicao do teste; encerra o programa se ela falhar. */
static void verificar(int condicao, const char *descricao) {
    if (!condicao) {
        printf("FALHOU: %s\n", descricao);
        exit(EXIT_FAILURE);
    }
    printf("OK: %s\n", descricao);
}

/* Empilha uma acao e encerra o programa se faltar memoria. */
static void registrar(Pilha *pilha, int id, const char *descricao) {
    Acao acao;

    acao.id = id;
    /* snprintf nunca ultrapassa o tamanho do vetor. */
    snprintf(acao.descricao, sizeof(acao.descricao), "%s", descricao);

    if (!push(pilha, acao)) {
        printf("Erro: memoria insuficiente.\n");
        liberar_pilha(pilha);
        exit(EXIT_FAILURE);
    }
}

static void testar_pilha_vazia(void) {
    Pilha pilha;
    Acao removida;

    printf("\n=== Teste 1: pilha vazia ===\n");
    inicializar_pilha(&pilha);
    exibir_pilha(&pilha);

    verificar(pilha.topo == NULL, "topo inicia com NULL");
    verificar(pop(&pilha, &removida) == 0, "pop em pilha vazia retorna 0");
    verificar(pilha.topo == NULL, "pilha continua vazia");
}

static void testar_um_elemento(void) {
    Pilha pilha;
    Acao removida;

    printf("\n=== Teste 2: um elemento ===\n");
    inicializar_pilha(&pilha);
    registrar(&pilha, 1, "Abrir atendimento");
    exibir_pilha(&pilha);

    verificar(pilha.topo != NULL && pilha.topo->proximo == NULL,
              "existe exatamente um no");
    verificar(pop(&pilha, &removida) == 1, "pop retorna 1");
    verificar(removida.id == 1 &&
              strcmp(removida.descricao, "Abrir atendimento") == 0,
              "acao removida e a que foi inserida");
    verificar(pilha.topo == NULL, "pilha ficou vazia");
}

static void testar_varios_elementos(void) {
    Pilha pilha;
    Acao removida;

    printf("\n=== Teste 3: varios elementos ===\n");
    inicializar_pilha(&pilha);
    registrar(&pilha, 1, "Abrir atendimento");
    registrar(&pilha, 2, "Registrar pedido");
    registrar(&pilha, 3, "Aplicar desconto");

    printf("Do topo ate a base:\n");
    No *topo_antes = pilha.topo;
    exibir_pilha(&pilha);
    verificar(pilha.topo == topo_antes, "exibir nao altera o topo");

    /* LIFO: os ids devem sair na ordem 3, 2, 1. */
    for (int esperado = 3; esperado >= 1; esperado--) {
        verificar(pop(&pilha, &removida) == 1, "pop retorna 1");
        printf("Removida: [%d] %s\n", removida.id, removida.descricao);
        verificar(removida.id == esperado, "ordem LIFO respeitada");
    }

    verificar(pop(&pilha, &removida) == 0, "pop apos esvaziar retorna 0");

    /* Libera o que sobrar quando a pilha nao e esvaziada manualmente. */
    registrar(&pilha, 4, "Fechar conta");
    registrar(&pilha, 5, "Emitir recibo");
    liberar_pilha(&pilha);
    verificar(pilha.topo == NULL, "liberar_pilha esvazia a pilha");
}

int main(void) {
    testar_pilha_vazia();
    testar_um_elemento();
    testar_varios_elementos();

    printf("\nTodos os testes passaram.\n");
    return 0;
}

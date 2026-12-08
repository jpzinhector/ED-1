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

static void registrar(Pilha *pilha, int id, const char *descricao) {
    Acao acao;

    acao.id = id;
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
    Acao copia = { -1, "sentinela" };

    printf("\n=== Teste 1: pilha vazia ===\n");
    inicializar_pilha(&pilha);
    exibir_pilha(&pilha);

    verificar(pilha.topo == NULL, "topo inicia com NULL");
    verificar(esta_vazia(&pilha) == 1, "esta_vazia retorna 1");
    verificar(esta_vazia(NULL) == 1, "esta_vazia(NULL) retorna 1");
    verificar(peek(&pilha, &copia) == 0, "peek em pilha vazia retorna 0");
    verificar(copia.id == -1 && strcmp(copia.descricao, "sentinela") == 0,
              "peek falho nao altera o destino");
    verificar(peek(&pilha, NULL) == 0, "peek com destino NULL retorna 0");
    verificar(tamanho_pilha(&pilha) == 0, "tamanho 0");
    verificar(pop(&pilha, &removida) == 0, "pop em pilha vazia retorna 0");
}

static void testar_um_elemento(void) {
    Pilha pilha;
    Acao removida, copia;

    printf("\n=== Teste 2: um elemento ===\n");
    inicializar_pilha(&pilha);
    registrar(&pilha, 1, "Abrir atendimento");

    verificar(esta_vazia(&pilha) == 0, "esta_vazia retorna 0");
    verificar(peek(&pilha, &copia) == 1, "peek retorna 1");
    verificar(copia.id == 1 && strcmp(copia.descricao, "Abrir atendimento") == 0,
              "peek copia a acao do topo");
    verificar(tamanho_pilha(&pilha) == 1, "peek nao remove: tamanho continua 1");
    verificar(pop(&pilha, &removida) == 1 && removida.id == 1, "pop remove a acao");
    verificar(esta_vazia(&pilha) == 1, "pilha ficou vazia");
    verificar(peek(&pilha, &copia) == 0, "peek apos esvaziar retorna 0");
}

static void testar_varios_elementos(void) {
    Pilha pilha;
    Acao removida, copia;

    printf("\n=== Teste 3: varios elementos ===\n");
    inicializar_pilha(&pilha);
    registrar(&pilha, 1, "Abrir atendimento");
    registrar(&pilha, 2, "Registrar pedido");
    registrar(&pilha, 3, "Aplicar desconto");

    /* Estado antes do peek. */
    No *topo_antes = pilha.topo;
    No *proximo_antes = pilha.topo->proximo;
    int tamanho_antes = tamanho_pilha(&pilha);

    verificar(peek(&pilha, &copia) == 1 && copia.id == 3, "peek devolve o topo (id 3)");

    /* Estado depois do peek. */
    verificar(pilha.topo == topo_antes, "peek nao muda o topo");
    verificar(pilha.topo->proximo == proximo_antes, "peek nao muda o encadeamento");
    verificar(tamanho_pilha(&pilha) == tamanho_antes, "tamanho igual antes e depois");

    printf("Exibicao apos o peek:\n");
    exibir_pilha(&pilha);

    /* A copia e independente: alterar a copia nao afeta a pilha. */
    copia.id = 999;
    verificar(pilha.topo->acao.id == 3, "copia e independente do no");

    for (int esperado = 3; esperado >= 1; esperado--) {
        verificar(pop(&pilha, &removida) == 1 && removida.id == esperado,
                  "ordem LIFO respeitada");
    }
    verificar(pop(&pilha, &removida) == 0, "pop apos esvaziar retorna 0");

    registrar(&pilha, 4, "Fechar conta");
    registrar(&pilha, 5, "Emitir recibo");
    liberar_pilha(&pilha);
    verificar(esta_vazia(&pilha), "liberar_pilha esvazia a pilha");
}

int main(void) {
    testar_pilha_vazia();
    testar_um_elemento();
    testar_varios_elementos();

    printf("\nTodos os testes passaram.\n");
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pilha.h"

/* Le uma linha e remove o '\n'. Retorna 0 no fim da entrada. */
static int ler_texto(const char *prompt, char *destino, int tamanho) {
    printf("%s", prompt);
    if (fgets(destino, tamanho, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n') {
        destino[len - 1] = '\0';
    }
    return 1;
}

/* Le uma opcao inteira; devolve -1 se a entrada for invalida ou acabar. */
static int ler_opcao(void) {
    char buffer[32];
    int valor;

    if (!ler_texto("Escolha: ", buffer, (int)sizeof(buffer))) {
        return -1;
    }
    return sscanf(buffer, "%d", &valor) == 1 ? valor : -1;
}

static void exibir_menu(void) {
    printf("\n=== HISTORICO DO ATENDENTE ===\n");
    printf("1 - Registrar acao\n");
    printf("2 - Ver acao a desfazer\n");
    printf("3 - Desfazer ultima acao\n");
    printf("4 - Exibir historico\n");
    printf("0 - Sair\n");
}

static void registrar_acao(Pilha *pilha, int *proximo_id) {
    Acao acao;

    acao.id = *proximo_id;
    if (!ler_texto("Descricao: ", acao.descricao, TAM_DESCRICAO) ||
        acao.descricao[0] == '\0') {
        printf("Descricao vazia: nada foi registrado.\n");
        return;
    }
    if (!push(pilha, acao)) {
        printf("Erro: memoria insuficiente.\n");
        return;
    }
    (*proximo_id)++;
    printf("Acao [%d] registrada.\n", acao.id);
}

static void ver_acao_a_desfazer(const Pilha *pilha) {
    Acao topo;

    /* A validacao de pilha vazia fica dentro de peek (que usa esta_vazia). */
    if (!peek(pilha, &topo)) {
        printf("Nao ha acao para desfazer.\n");
        return;
    }
    printf("Proxima a desfazer: [%d] %s\n", topo.id, topo.descricao);
}

static void desfazer_acao(Pilha *pilha) {
    Acao removida;

    if (!pop(pilha, &removida)) {
        printf("Nao ha acao para desfazer.\n");
        return;
    }
    printf("Desfeita: [%d] %s\n", removida.id, removida.descricao);
}

int main(void) {
    Pilha pilha;
    int proximo_id = 1;
    int opcao;

    inicializar_pilha(&pilha);

    do {
        exibir_menu();
        printf("(%d acao(oes) no historico)\n", tamanho_pilha(&pilha));
        opcao = ler_opcao();

        switch (opcao) {
            case 1: registrar_acao(&pilha, &proximo_id); break;
            case 2: ver_acao_a_desfazer(&pilha); break;
            case 3: desfazer_acao(&pilha); break;
            case 4: exibir_pilha(&pilha); break;
            case 0: break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    liberar_pilha(&pilha);
    return 0;
}

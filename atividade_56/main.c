#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pilha.h"
#include "fila.h"
#include "atendimento.h"

#define ARQUIVO_HISTORICO "historico.bin"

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
    printf("5 - Exibir em ordem cronologica (da mais antiga a mais recente)\n");
    printf("6 - Salvar historico\n");
    printf("7 - Carregar historico\n");
    printf("8 - Jogador entra na fila de suporte\n");
    printf("9 - Atender proximo jogador (pede confirmacao)\n");
    printf("10 - Exibir fila de suporte\n");
    printf("11 - Ver proximo jogador (sem retirar da fila)\n");
    printf("0 - Sair (salva automaticamente)\n");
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

static void jogador_entra_na_fila(Fila *fila, int *proximo_jogador) {
    Jogador jogador;

    jogador.id = *proximo_jogador;
    if (!ler_texto("Nome do jogador: ", jogador.nome, TAM_NOME_JOGADOR) ||
        jogador.nome[0] == '\0') {
        printf("Nome vazio: ninguem entrou na fila.\n");
        return;
    }
    if (!inserir_fila(fila, jogador)) {
        printf("Erro: memoria insuficiente.\n");
        return;
    }
    (*proximo_jogador)++;
    printf("Jogador [%d] %s entrou na fila (posicao %d).\n",
           jogador.id, jogador.nome, tamanho_fila(fila));
}

static void ver_proximo_jogador(const Fila *fila) {
    Jogador proximo;

    /* peek_fila informa a falha: nenhuma validacao repetida aqui. */
    if (!peek_fila(fila, &proximo)) {
        printf("Nao ha jogadores aguardando.\n");
        return;
    }
    printf("Proximo jogador: [%d] %s\n", proximo.id, proximo.nome);
}

static void atender_jogador(Fila *fila, Pilha *pilha, int *proximo_id) {
    Jogador proximo, atendido;
    Acao topo;
    char resposta[16];
    int resultado;

    /* 1. Mostra quem e o proximo ANTES de qualquer remocao. */
    if (!peek_fila(fila, &proximo)) {
        printf("Nao ha jogadores aguardando.\n");
        return;
    }
    printf("Proximo jogador: [%d] %s\n", proximo.id, proximo.nome);

    /* 2. O dequeue so acontece se o atendente confirmar. */
    if (!ler_texto("Confirmar atendimento? (s/n): ", resposta, (int)sizeof(resposta)) ||
        (resposta[0] != 's' && resposta[0] != 'S')) {
        printf("Atendimento cancelado: o jogador continua na fila.\n");
        return;
    }

    /* 3. Remove da fila e registra a acao na pilha. */
    resultado = concluir_atendimento(fila, pilha, *proximo_id, &atendido);
    if (resultado != 1) {
        printf("Nao foi possivel concluir o atendimento.\n");
        return;
    }
    (*proximo_id)++;
    printf("Atendimento concluido: [%d] %s\n", atendido.id, atendido.nome);

    /* 4. Demonstra o novo estado das duas estruturas. */
    printf("--- Fila agora (%d) ---\n", tamanho_fila(fila));
    exibir_fila(fila);
    if (peek(pilha, &topo)) {
        printf("--- Novo topo da pilha: [%d] %s ---\n", topo.id, topo.descricao);
    }
}

static void exibir_cronologica(Pilha *pilha) {
    /* Inverte, exibe e inverte de novo: a pilha volta exatamente como estava. */
    inverter_pilha(pilha);
    exibir_pilha(pilha);
    inverter_pilha(pilha);
}

static void salvar_historico(const Pilha *pilha) {
    if (salvar_pilha(pilha, ARQUIVO_HISTORICO)) {
        printf("Historico salvo em %s.\n", ARQUIVO_HISTORICO);
    } else {
        printf("Erro ao salvar o historico.\n");
    }
}

static void carregar_historico(Pilha *pilha, int *proximo_id) {
    int resultado = carregar_pilha(pilha, ARQUIVO_HISTORICO);

    if (resultado == 1) {
        /* Continua a numeracao depois do maior id carregado. */
        int maior = 0;
        for (const No *n = pilha->topo; n != NULL; n = n->proximo) {
            if (n->acao.id > maior) {
                maior = n->acao.id;
            }
        }
        *proximo_id = maior + 1;
        printf("Historico carregado (%d acao(oes)).\n", tamanho_pilha(pilha));
    } else if (resultado == 0) {
        printf("Nenhum historico salvo: pilha vazia.\n");
    } else {
        printf("Erro ao carregar o historico; pilha mantida.\n");
    }
}

int main(void) {
    Pilha pilha;
    Fila fila;
    int proximo_id = 1;
    int proximo_jogador = 1;
    int opcao;

    inicializar_pilha(&pilha);
    inicializar_fila(&fila);
    carregar_historico(&pilha, &proximo_id);

    do {
        exibir_menu();
        printf("(%d acao(oes) no historico, %d jogador(es) na fila)\n",
               tamanho_pilha(&pilha), tamanho_fila(&fila));
        opcao = ler_opcao();

        switch (opcao) {
            case 1: registrar_acao(&pilha, &proximo_id); break;
            case 2: ver_acao_a_desfazer(&pilha); break;
            case 3: desfazer_acao(&pilha); break;
            case 4: exibir_pilha(&pilha); break;
            case 5: exibir_cronologica(&pilha); break;
            case 6: salvar_historico(&pilha); break;
            case 7: carregar_historico(&pilha, &proximo_id); break;
            case 8: jogador_entra_na_fila(&fila, &proximo_jogador); break;
            case 9: atender_jogador(&fila, &pilha, &proximo_id); break;
            case 11: ver_proximo_jogador(&fila); break;
            case 10: exibir_fila(&fila); break;
            case 0: salvar_historico(&pilha); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    liberar_pilha(&pilha);
    liberar_fila(&fila);
    return 0;
}

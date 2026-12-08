#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pilha.h"
#include "fila.h"
#include "atendimento.h"

#define ARQUIVO_HISTORICO "historico.bin"
#define ARQUIVO_FILA "fila.bin"
#define ARQUIVO_CONTADORES "contadores.bin"

/* Todo o estado do gerenciador em um unico lugar. */
typedef struct {
    Pilha historico;      /* acoes executadas (LIFO) */
    Fila fila;            /* jogadores aguardando suporte (FIFO) */
    int proximo_id_acao;  /* proximo id de acao do historico */
    int proximo_id_jogador;
} Sistema;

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

#define OPCAO_INVALIDA (-1)
#define OPCAO_FIM_ENTRADA (-2)

/* Le uma opcao inteira; devolve OPCAO_INVALIDA ou OPCAO_FIM_ENTRADA nos casos de erro. */
static int ler_opcao(void) {
    char buffer[32];
    int valor;

    if (!ler_texto("Escolha: ", buffer, (int)sizeof(buffer))) {
        return OPCAO_FIM_ENTRADA;
    }
    return sscanf(buffer, "%d", &valor) == 1 ? valor : OPCAO_INVALIDA;
}

static void exibir_menu(const Sistema *s) {
    printf("\n=== GERENCIADOR DE SUPORTE ===\n");
    printf("(%d jogador(es) na fila | %d acao(oes) no historico)\n",
           tamanho_fila(&s->fila), tamanho_pilha(&s->historico));
    printf("-- Fila e atendimento --\n");
    printf(" 1 - Cadastrar jogador na fila\n");
    printf(" 2 - Consultar proximo jogador (sem retirar)\n");
    printf(" 3 - Atender proximo jogador (pede confirmacao)\n");
    printf(" 4 - Exibir fila\n");
    printf("-- Historico de acoes --\n");
    printf(" 5 - Registrar acao manual\n");
    printf(" 6 - Consultar ultima acao (sem retirar)\n");
    printf(" 7 - Desfazer ultima acao\n");
    printf(" 8 - Auditar: exibir historico (mais recente primeiro)\n");
    printf(" 9 - Auditar: exibir historico em ordem cronologica\n");
    printf("-- Persistencia --\n");
    printf("10 - Salvar tudo\n");
    printf("11 - Carregar tudo (substitui o estado atual)\n");
    printf(" 0 - Sair\n");
}

/* ---------- Fila e atendimento ---------- */

static void cadastrar_jogador(Sistema *s) {
    Jogador jogador;

    jogador.id = s->proximo_id_jogador;
    if (!ler_texto("Nome do jogador: ", jogador.nome, TAM_NOME_JOGADOR) ||
        jogador.nome[0] == '\0') {
        printf("Nome vazio: ninguem entrou na fila.\n");
        return;
    }
    if (!inserir_fila(&s->fila, jogador)) {
        printf("Erro: memoria insuficiente.\n");
        return;
    }
    s->proximo_id_jogador++;
    printf("Jogador [%d] %s entrou na fila (posicao %d).\n",
           jogador.id, jogador.nome, tamanho_fila(&s->fila));
}

static void consultar_proximo_jogador(const Sistema *s) {
    Jogador proximo;

    /* peek_fila informa a falha: nenhuma validacao repetida aqui. */
    if (!peek_fila(&s->fila, &proximo)) {
        printf("Nao ha jogadores aguardando.\n");
        return;
    }
    printf("Proximo jogador: [%d] %s\n", proximo.id, proximo.nome);
}

static void atender_jogador(Sistema *s) {
    Jogador proximo, atendido;
    Acao topo;
    char resposta[16];

    /* 1. Mostra quem e o proximo ANTES de qualquer remocao. */
    if (!peek_fila(&s->fila, &proximo)) {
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
    if (concluir_atendimento(&s->fila, &s->historico, s->proximo_id_acao, &atendido) != 1) {
        printf("Nao foi possivel concluir o atendimento.\n");
        return;
    }
    s->proximo_id_acao++;
    printf("Atendimento concluido: [%d] %s\n", atendido.id, atendido.nome);

    /* 4. Demonstra o novo estado das duas estruturas. */
    printf("--- Fila agora (%d) ---\n", tamanho_fila(&s->fila));
    exibir_fila(&s->fila);
    if (peek(&s->historico, &topo)) {
        printf("--- Novo topo da pilha: [%d] %s ---\n", topo.id, topo.descricao);
    }
}

/* ---------- Historico de acoes ---------- */

static void registrar_acao(Sistema *s) {
    Acao acao;

    acao.id = s->proximo_id_acao;
    if (!ler_texto("Descricao: ", acao.descricao, TAM_DESCRICAO) ||
        acao.descricao[0] == '\0') {
        printf("Descricao vazia: nada foi registrado.\n");
        return;
    }
    if (!push(&s->historico, acao)) {
        printf("Erro: memoria insuficiente.\n");
        return;
    }
    s->proximo_id_acao++;
    printf("Acao [%d] registrada.\n", acao.id);
}

static void consultar_ultima_acao(const Sistema *s) {
    Acao topo;

    if (!peek(&s->historico, &topo)) {
        printf("Nao ha acao para desfazer.\n");
        return;
    }
    printf("Proxima a desfazer: [%d] %s\n", topo.id, topo.descricao);
}

static void desfazer_acao(Sistema *s) {
    Acao removida;

    if (!pop(&s->historico, &removida)) {
        printf("Nao ha acao para desfazer.\n");
        return;
    }
    printf("Desfeita: [%d] %s\n", removida.id, removida.descricao);
}

static void exibir_cronologica(Sistema *s) {
    /* Inverte, exibe e inverte de novo: a pilha volta exatamente como estava. */
    inverter_pilha(&s->historico);
    exibir_pilha(&s->historico);
    inverter_pilha(&s->historico);
}

/* ---------- Persistencia ---------- */

/* Grava os dois contadores para que ids nao se repitam depois de reiniciar. */
static int salvar_contadores(const Sistema *s) {
    FILE *arquivo = fopen(ARQUIVO_CONTADORES, "wb");
    int ok;

    if (arquivo == NULL) {
        return 0;
    }
    ok = fwrite(&s->proximo_id_acao, sizeof(int), 1, arquivo) == 1 &&
         fwrite(&s->proximo_id_jogador, sizeof(int), 1, arquivo) == 1;
    if (fclose(arquivo) != 0) {
        ok = 0;
    }
    return ok;
}

/* Le os contadores; se o arquivo faltar ou estiver incompleto, nao altera nada. */
static void carregar_contadores(Sistema *s) {
    int acao, jogador;
    FILE *arquivo = fopen(ARQUIVO_CONTADORES, "rb");

    if (arquivo == NULL) {
        return;
    }
    if (fread(&acao, sizeof(int), 1, arquivo) == 1 &&
        fread(&jogador, sizeof(int), 1, arquivo) == 1) {
        if (acao > s->proximo_id_acao) {
            s->proximo_id_acao = acao;
        }
        if (jogador > s->proximo_id_jogador) {
            s->proximo_id_jogador = jogador;
        }
    }
    fclose(arquivo);
}

/* Garante que os proximos ids sejam maiores que os ids carregados. */
static void ajustar_contadores(Sistema *s) {
    s->proximo_id_acao = 1;
    s->proximo_id_jogador = 1;

    for (const No *n = s->historico.topo; n != NULL; n = n->proximo) {
        if (n->acao.id >= s->proximo_id_acao) {
            s->proximo_id_acao = n->acao.id + 1;
        }
    }
    for (const NoFila *n = s->fila.inicio; n != NULL; n = n->proximo) {
        if (n->jogador.id >= s->proximo_id_jogador) {
            s->proximo_id_jogador = n->jogador.id + 1;
        }
    }
    carregar_contadores(s);
}

static void salvar_tudo(const Sistema *s) {
    if (salvar_pilha(&s->historico, ARQUIVO_HISTORICO)) {
        printf("Historico salvo em %s.\n", ARQUIVO_HISTORICO);
    } else {
        printf("Erro ao salvar o historico.\n");
    }
    if (salvar_fila(&s->fila, ARQUIVO_FILA)) {
        printf("Fila salva em %s.\n", ARQUIVO_FILA);
    } else {
        printf("Erro ao salvar a fila.\n");
    }
    if (!salvar_contadores(s)) {
        printf("Erro ao salvar os contadores.\n");
    }
}

/* Mostra o resultado de uma carga (1, 0 ou -1). */
static void relatar_carga(const char *nome, int resultado, int quantidade) {
    if (resultado == 1) {
        printf("%s: %d item(ns) carregado(s).\n", nome, quantidade);
    } else if (resultado == 0) {
        printf("Nenhum arquivo de %s: comecando vazio.\n", nome);
    } else {
        printf("Erro ao carregar %s; estado mantido.\n", nome);
    }
}

static void carregar_tudo(Sistema *s) {
    int resultado;

    /*
     * Cada carga substitui o conteudo atual, entao repetir nao duplica nada.
     * A contagem so pode ser lida DEPOIS da carga, por isso fica em outra instrucao
     * (a ordem de avaliacao dos argumentos de uma chamada nao e definida em C).
     */
    resultado = carregar_pilha(&s->historico, ARQUIVO_HISTORICO);
    relatar_carga("Historico", resultado, tamanho_pilha(&s->historico));

    resultado = carregar_fila(&s->fila, ARQUIVO_FILA);
    relatar_carga("Fila", resultado, tamanho_fila(&s->fila));

    ajustar_contadores(s);
}

/* ---------- Encerramento ---------- */

static void encerrar(Sistema *s, int perguntar) {
    char resposta[16];

    if (perguntar) {
        int salvar = 1; /* sem resposta valida, o padrao e salvar */

        if (ler_texto("Salvar o estado antes de sair? (s/n): ", resposta, (int)sizeof(resposta)) &&
            (resposta[0] == 'n' || resposta[0] == 'N')) {
            salvar = 0;
        }
        if (salvar) {
            salvar_tudo(s);
        } else {
            printf("Saindo sem salvar.\n");
        }
    } else {
        salvar_tudo(s);
    }

    /* Libera todos os nos que ainda existem. */
    liberar_pilha(&s->historico);
    liberar_fila(&s->fila);
}

int main(void) {
    Sistema sistema;
    int opcao;
    int fim_entrada = 0;

    inicializar_pilha(&sistema.historico);
    inicializar_fila(&sistema.fila);
    sistema.proximo_id_acao = 1;
    sistema.proximo_id_jogador = 1;

    /* Arquivos ausentes nao sao erro: o sistema segue com estruturas vazias. */
    carregar_tudo(&sistema);

    do {
        exibir_menu(&sistema);
        opcao = ler_opcao();

        switch (opcao) {
            case 1: cadastrar_jogador(&sistema); break;
            case 2: consultar_proximo_jogador(&sistema); break;
            case 3: atender_jogador(&sistema); break;
            case 4: exibir_fila(&sistema.fila); break;
            case 5: registrar_acao(&sistema); break;
            case 6: consultar_ultima_acao(&sistema); break;
            case 7: desfazer_acao(&sistema); break;
            case 8: exibir_pilha(&sistema.historico); break;
            case 9: exibir_cronologica(&sistema); break;
            case 10: salvar_tudo(&sistema); break;
            case 11: carregar_tudo(&sistema); break;
            case 0: break;
            case OPCAO_FIM_ENTRADA: fim_entrada = 1; opcao = 0; break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    /* Entrada encerrada (EOF) nao permite perguntar: salva direto. */
    encerrar(&sistema, !fim_entrada);
    return 0;
}

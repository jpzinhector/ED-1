#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pilha.h"
#include "fila.h"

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

#define ARQ_TESTE "teste_pilha.bin"

/* Ids do topo ate a base em um vetor; devolve a quantidade. */
static int ids_da_pilha(const Pilha *pilha, int *ids, int max) {
    int n = 0;
    for (const No *a = pilha->topo; a != NULL && n < max; a = a->proximo) {
        ids[n++] = a->acao.id;
    }
    return n;
}

static long tamanho_arquivo(const char *caminho) {
    FILE *f = fopen(caminho, "rb");
    long t = -1;
    if (f != NULL) {
        fseek(f, 0, SEEK_END);
        t = ftell(f);
        fclose(f);
    }
    return t;
}

static void testar_inversao(void) {
    Pilha pilha;
    No *nos[3];
    int ids[8];

    printf("\n=== Teste 4: inversao ===\n");
    inicializar_pilha(&pilha);
    inverter_pilha(&pilha);
    verificar(esta_vazia(&pilha), "inverter pilha vazia nao quebra");
    inverter_pilha(NULL);
    verificar(1, "inverter NULL nao quebra");

    registrar(&pilha, 1, "A");
    inverter_pilha(&pilha);
    verificar(tamanho_pilha(&pilha) == 1 && pilha.topo->acao.id == 1,
              "um elemento permanece igual");

    registrar(&pilha, 2, "B");
    registrar(&pilha, 3, "C");
    nos[0] = pilha.topo;
    nos[1] = pilha.topo->proximo;
    nos[2] = pilha.topo->proximo->proximo;

    inverter_pilha(&pilha);
    verificar(ids_da_pilha(&pilha, ids, 8) == 3 &&
              ids[0] == 1 && ids[1] == 2 && ids[2] == 3, "ordem invertida (1,2,3)");
    verificar(pilha.topo == nos[2] && pilha.topo->proximo == nos[1] &&
              nos[0]->proximo == NULL, "mesmos nos reencadeados, sem perder nem duplicar");
    verificar(tamanho_pilha(&pilha) == 3, "tamanho preservado");

    inverter_pilha(&pilha);
    verificar(pilha.topo == nos[0], "inverter duas vezes volta ao original");
    liberar_pilha(&pilha);
}

static void testar_salvar_carregar(void) {
    Pilha origem, destino;
    int ids[8];
    FILE *f;
    unsigned char lixo[10] = {1,2,3,4,5,6,7,8,9,10};

    printf("\n=== Teste 5: arquivo ===\n");
    remove(ARQ_TESTE);

    inicializar_pilha(&destino);
    registrar(&destino, 99, "existente");
    verificar(carregar_pilha(&destino, ARQ_TESTE) == 0, "arquivo inexistente retorna 0");
    verificar(destino.topo != NULL && destino.topo->acao.id == 99,
              "pilha nao e alterada se o arquivo nao existe");
    liberar_pilha(&destino);

    inicializar_pilha(&origem);
    verificar(salvar_pilha(&origem, ARQ_TESTE) == 1, "salva pilha vazia");
    verificar(tamanho_arquivo(ARQ_TESTE) == 0, "arquivo da pilha vazia tem 0 bytes");
    inicializar_pilha(&destino);
    verificar(carregar_pilha(&destino, ARQ_TESTE) == 1 && esta_vazia(&destino),
              "carrega arquivo vazio como pilha vazia");

    registrar(&origem, 1, "Abrir atendimento");
    registrar(&origem, 2, "Registrar pedido");
    registrar(&origem, 3, "Aplicar desconto");
    verificar(salvar_pilha(&origem, ARQ_TESTE) == 1, "salvar retorna 1");
    verificar(tamanho_arquivo(ARQ_TESTE) == 3L * (long)sizeof(Acao),
              "arquivo tem so os dados (3 registros, sem ponteiros)");

    verificar(carregar_pilha(&destino, ARQ_TESTE) == 1, "carregar retorna 1");
    verificar(tamanho_pilha(&destino) == 3, "3 acoes carregadas, sem duplicar");
    verificar(ids_da_pilha(&destino, ids, 8) == 3 &&
              ids[0] == 3 && ids[1] == 2 && ids[2] == 1,
              "ordem do salvamento restaurada (topo 3)");
    verificar(strcmp(destino.topo->acao.descricao, "Aplicar desconto") == 0,
              "dados restaurados");
    verificar(carregar_pilha(&destino, ARQ_TESTE) == 1 && tamanho_pilha(&destino) == 3,
              "carregar de novo substitui, nao acumula");

    /* Arquivo cortado no meio do ultimo registro: usa so os completos. */
    f = fopen(ARQ_TESTE, "ab");
    fwrite(lixo, 1, sizeof(lixo), f);
    fclose(f);
    verificar(carregar_pilha(&destino, ARQ_TESTE) == 1 && tamanho_pilha(&destino) == 3,
              "registro final incompleto e ignorado");

    verificar(salvar_pilha(&origem, "pasta_inexistente/x.bin") == 0,
              "falha ao abrir arquivo para gravar retorna 0");
    verificar(salvar_pilha(NULL, ARQ_TESTE) == 0, "salvar NULL retorna 0");

    liberar_pilha(&origem);
    liberar_pilha(&destino);
    remove(ARQ_TESTE);
}

static void testar_inversao_do_push(void) {
    Pilha original, ingenua;
    Acao a;
    int ids[8];

    printf("\n=== Teste 6: inversao causada pelo push na leitura ===\n");
    inicializar_pilha(&original);
    inicializar_pilha(&ingenua);
    registrar(&original, 1, "A");
    registrar(&original, 2, "B");
    registrar(&original, 3, "C");

    /* Releitura ingenua: percorre topo->base fazendo push. */
    for (const No *n = original.topo; n != NULL; n = n->proximo) {
        a = n->acao;
        push(&ingenua, a);
    }
    verificar(ids_da_pilha(&ingenua, ids, 8) == 3 && ids[0] == 1 && ids[2] == 3,
              "push sucessivo inverte a pilha (topo vira 1)");
    inverter_pilha(&ingenua);
    verificar(ids_da_pilha(&ingenua, ids, 8) == 3 && ids[0] == 3 && ids[2] == 1,
              "uma inversao corrige (topo volta a 3)");
    liberar_pilha(&original);
    liberar_pilha(&ingenua);
}

static void entrar(Fila *fila, int id, const char *nome) {
    Jogador j;

    j.id = id;
    snprintf(j.nome, sizeof(j.nome), "%s", nome);
    if (!inserir_fila(fila, j)) {
        printf("Erro: memoria insuficiente.\n");
        liberar_fila(fila);
        exit(EXIT_FAILURE);
    }
}

static void testar_fila_vazia(void) {
    Fila fila;
    Jogador removido = { -1, "sentinela" };

    printf("\n=== Teste 7: fila vazia ===\n");
    inicializar_fila(&fila);
    exibir_fila(&fila);

    verificar(fila.inicio == NULL && fila.fim == NULL, "inicio e fim iniciam com NULL");
    verificar(esta_vazia_fila(&fila) == 1, "esta_vazia_fila retorna 1");
    verificar(esta_vazia_fila(NULL) == 1, "esta_vazia_fila(NULL) retorna 1");
    verificar(remover_fila(&fila, &removido) == 0, "remover em fila vazia retorna 0");
    verificar(removido.id == -1, "remocao falha nao altera o destino");
    verificar(fila.inicio == NULL && fila.fim == NULL, "fila continua vazia");
    verificar(tamanho_fila(&fila) == 0, "tamanho 0");
    verificar(inserir_fila(NULL, removido) == 0, "inserir em fila NULL retorna 0");
}

static void testar_fila_um_elemento(void) {
    Fila fila;
    Jogador removido;

    printf("\n=== Teste 8: fila com um elemento ===\n");
    inicializar_fila(&fila);
    entrar(&fila, 1, "Ana");
    exibir_fila(&fila);

    verificar(fila.inicio != NULL && fila.inicio == fila.fim,
              "inicio e fim apontam para o mesmo no");
    verificar(fila.inicio->proximo == NULL, "unico no aponta para NULL");

    verificar(remover_fila(&fila, &removido) == 1, "remover retorna 1");
    verificar(removido.id == 1 && strcmp(removido.nome, "Ana") == 0,
              "jogador removido e o inserido");
    verificar(fila.inicio == NULL, "inicio virou NULL");
    verificar(fila.fim == NULL, "fim tambem virou NULL");
    verificar(remover_fila(&fila, &removido) == 0, "nova remocao retorna 0");

    /* A fila precisa continuar utilizavel depois de esvaziar. */
    entrar(&fila, 2, "Bia");
    verificar(fila.inicio == fila.fim && fila.inicio->jogador.id == 2,
              "inserir apos esvaziar funciona");
    liberar_fila(&fila);
}

static void testar_fila_varios_elementos(void) {
    Fila fila;
    Jogador removido;
    NoFila *inicio_antes, *fim_antes;

    printf("\n=== Teste 9: fila com varios elementos ===\n");
    inicializar_fila(&fila);
    entrar(&fila, 1, "Ana");
    verificar(fila.fim->jogador.id == 1, "fim e o primeiro inserido");
    entrar(&fila, 2, "Bia");
    entrar(&fila, 3, "Caio");

    verificar(fila.inicio->jogador.id == 1, "inicio continua sendo o mais antigo");
    verificar(fila.fim->jogador.id == 3 && fila.fim->proximo == NULL,
              "fim e o ultimo inserido e aponta para NULL");
    verificar(tamanho_fila(&fila) == 3, "tamanho 3");

    inicio_antes = fila.inicio;
    fim_antes = fila.fim;
    printf("Do inicio ate o fim:\n");
    exibir_fila(&fila);
    verificar(fila.inicio == inicio_antes && fila.fim == fim_antes &&
              tamanho_fila(&fila) == 3, "exibir nao altera a fila");

    /* FIFO: saem na ordem de chegada 1, 2, 3. */
    for (int esperado = 1; esperado <= 3; esperado++) {
        verificar(remover_fila(&fila, &removido) == 1 && removido.id == esperado,
                  "ordem FIFO respeitada");
        if (esperado < 3) {
            verificar(fila.inicio != NULL && fila.fim != NULL && fila.fim->jogador.id == 3,
                      "fim preservado enquanto restam elementos");
        }
    }
    verificar(fila.inicio == NULL && fila.fim == NULL,
              "ao remover o ultimo, inicio e fim viram NULL");

    entrar(&fila, 4, "Duda");
    entrar(&fila, 5, "Eli");
    liberar_fila(&fila);
    verificar(esta_vazia_fila(&fila) && fila.fim == NULL, "liberar_fila esvazia a fila");
}

int main(void) {
    testar_pilha_vazia();
    testar_um_elemento();
    testar_varios_elementos();
    testar_inversao();
    testar_salvar_carregar();
    testar_inversao_do_push();
    testar_fila_vazia();
    testar_fila_um_elemento();
    testar_fila_varios_elementos();

    printf("\nTodos os testes passaram.\n");
    return 0;
}

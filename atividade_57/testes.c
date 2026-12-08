#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pilha.h"
#include "fila.h"
#include "atendimento.h"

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

static void testar_peek_fila(void) {
    Fila fila;
    Jogador copia = { -1, "sentinela" };
    NoFila *inicio_antes, *fim_antes;
    int tamanho_antes;

    printf("\n=== Teste 10: peek da fila ===\n");
    inicializar_fila(&fila);
    verificar(peek_fila(&fila, &copia) == 0, "peek em fila vazia retorna 0");
    verificar(copia.id == -1 && strcmp(copia.nome, "sentinela") == 0,
              "peek falho nao altera o destino");
    verificar(peek_fila(&fila, NULL) == 0, "peek com destino NULL retorna 0");
    verificar(peek_fila(NULL, &copia) == 0, "peek em fila NULL retorna 0");
    verificar(fila.inicio == NULL && fila.fim == NULL, "fila vazia continua vazia");

    entrar(&fila, 1, "Ana");
    verificar(peek_fila(&fila, &copia) == 1 && copia.id == 1, "peek com um elemento");
    verificar(fila.inicio == fila.fim && tamanho_fila(&fila) == 1,
              "um elemento: peek nao remove");

    entrar(&fila, 2, "Bia");
    entrar(&fila, 3, "Caio");
    inicio_antes = fila.inicio;
    fim_antes = fila.fim;
    tamanho_antes = tamanho_fila(&fila);

    verificar(peek_fila(&fila, &copia) == 1 && copia.id == 1 &&
              strcmp(copia.nome, "Ana") == 0, "peek devolve o primeiro (Ana)");
    verificar(fila.inicio == inicio_antes, "peek nao muda inicio");
    verificar(fila.fim == fim_antes, "peek nao muda fim");
    verificar(tamanho_fila(&fila) == tamanho_antes, "tamanho igual antes e depois");

    copia.id = 999;
    verificar(fila.inicio->jogador.id == 1, "copia e independente do no");
    liberar_fila(&fila);
}

static void testar_atendimento(void) {
    Fila fila;
    Pilha pilha;
    Jogador atendido = { -1, "sentinela" };
    Acao topo;
    NoFila *segundo;
    NoFila *fim_antes;

    printf("\n=== Teste 11: atendimento (fila + pilha) ===\n");
    inicializar_fila(&fila);
    inicializar_pilha(&pilha);

    verificar(concluir_atendimento(&fila, &pilha, 1, &atendido) == 0,
              "fila vazia: retorna 0");
    verificar(esta_vazia(&pilha) && atendido.id == -1,
              "fila vazia: pilha e destino intactos");

    entrar(&fila, 1, "Ana");
    entrar(&fila, 2, "Bia");
    entrar(&fila, 3, "Caio");
    segundo = fila.inicio->proximo;
    fim_antes = fila.fim;

    /* Consultar nao registra nada: a remocao so ocorre em concluir_atendimento. */
    verificar(peek_fila(&fila, &atendido) == 1 && esta_vazia(&pilha) &&
              tamanho_fila(&fila) == 3, "consulta antes de confirmar nao remove nem registra");

    verificar(concluir_atendimento(&fila, &pilha, 10, &atendido) == 1, "confirma: retorna 1");
    verificar(atendido.id == 1 && strcmp(atendido.nome, "Ana") == 0, "atendido e o primeiro (Ana)");
    verificar(fila.inicio == segundo && fila.fim == fim_antes && tamanho_fila(&fila) == 2,
              "novo inicio e o segundo; fim preservado; tamanho 2");
    verificar(peek(&pilha, &topo) == 1 && topo.id == 10 &&
              strcmp(topo.descricao, "Atendeu jogador 1: Ana") == 0,
              "novo topo da pilha registra o atendimento");
    printf("Fila agora:\n");
    exibir_fila(&fila);
    printf("Pilha agora:\n");
    exibir_pilha(&pilha);

    verificar(concluir_atendimento(&fila, &pilha, 11, NULL) == 1 &&
              concluir_atendimento(&fila, &pilha, 12, NULL) == 1,
              "atende os outros dois (destino NULL aceito)");
    verificar(fila.inicio == NULL && fila.fim == NULL, "fila esvaziou: inicio e fim NULL");
    verificar(tamanho_pilha(&pilha) == 3 && pilha.topo->acao.id == 12,
              "pilha tem 3 registros; topo e o mais recente");
    verificar(concluir_atendimento(&fila, &pilha, 13, &atendido) == 0 &&
              tamanho_pilha(&pilha) == 3, "fila vazia de novo: nada e empilhado");

    liberar_fila(&fila);
    liberar_pilha(&pilha);
}

#define ARQ_FILA_TESTE "teste_fila.bin"

static void testar_salvar_carregar_fila(void) {
    Fila origem, destino;
    Jogador j;
    FILE *f;
    unsigned char lixo[10] = {1,2,3,4,5,6,7,8,9,10};

    printf("\n=== Teste 12: persistencia da fila ===\n");
    remove(ARQ_FILA_TESTE);

    inicializar_fila(&destino);
    entrar(&destino, 99, "existente");
    verificar(carregar_fila(&destino, ARQ_FILA_TESTE) == 0, "arquivo inexistente retorna 0");
    verificar(tamanho_fila(&destino) == 1 && destino.inicio->jogador.id == 99,
              "fila nao e alterada se o arquivo nao existe");
    liberar_fila(&destino);

    inicializar_fila(&origem);
    verificar(salvar_fila(&origem, ARQ_FILA_TESTE) == 1, "salva fila vazia");
    inicializar_fila(&destino);
    verificar(carregar_fila(&destino, ARQ_FILA_TESTE) == 1 && esta_vazia_fila(&destino) &&
              destino.fim == NULL, "carrega arquivo vazio como fila vazia (fim NULL)");

    entrar(&origem, 1, "Ana");
    entrar(&origem, 2, "Bia");
    entrar(&origem, 3, "Caio");
    verificar(salvar_fila(&origem, ARQ_FILA_TESTE) == 1, "salvar retorna 1");
    verificar(tamanho_arquivo(ARQ_FILA_TESTE) == 3L * (long)sizeof(Jogador),
              "arquivo tem so os dados (3 registros, sem ponteiros)");

    verificar(carregar_fila(&destino, ARQ_FILA_TESTE) == 1, "carregar retorna 1");
    verificar(tamanho_fila(&destino) == 3, "3 jogadores carregados");
    verificar(destino.inicio->jogador.id == 1 && destino.inicio->proximo->jogador.id == 2 &&
              destino.fim->jogador.id == 3 && destino.fim->proximo == NULL,
              "ordem original restaurada (Ana, Bia, Caio) com fim correto");
    verificar(strcmp(destino.inicio->jogador.nome, "Ana") == 0, "dados restaurados");

    verificar(carregar_fila(&destino, ARQ_FILA_TESTE) == 1 && tamanho_fila(&destino) == 3,
              "carregamento repetido nao duplica a fila");

    j.id = 4;
    snprintf(j.nome, sizeof(j.nome), "%s", "Duda");
    verificar(inserir_fila(&destino, j) == 1 && destino.fim->jogador.id == 4 &&
              tamanho_fila(&destino) == 4, "fila carregada aceita novas insercoes no fim");

    f = fopen(ARQ_FILA_TESTE, "ab");
    fwrite(lixo, 1, sizeof(lixo), f);
    fclose(f);
    verificar(carregar_fila(&destino, ARQ_FILA_TESTE) == 1 && tamanho_fila(&destino) == 3,
              "registro final incompleto e ignorado");

    verificar(salvar_fila(&origem, "pasta_inexistente/x.bin") == 0,
              "falha ao abrir arquivo para gravar retorna 0");
    verificar(salvar_fila(NULL, ARQ_FILA_TESTE) == 0, "salvar NULL retorna 0");

    liberar_fila(&origem);
    liberar_fila(&destino);
    remove(ARQ_FILA_TESTE);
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
    testar_peek_fila();
    testar_atendimento();
    testar_salvar_carregar_fila();

    printf("\nTodos os testes passaram.\n");
    return 0;
}

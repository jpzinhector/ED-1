#ifndef FILA_H
#define FILA_H

#define TAM_NOME_JOGADOR 40

/* Dados de um jogador aguardando suporte. */
typedef struct {
    int id;
    char nome[TAM_NOME_JOGADOR];
} Jogador;

/* No da fila: guarda um jogador e aponta para o proximo a ser atendido. */
typedef struct NoFila {
    Jogador jogador;
    struct NoFila *proximo;
} NoFila;

/* A fila conhece as duas pontas: remove no inicio e insere no fim em O(1). */
typedef struct {
    NoFila *inicio;
    NoFila *fim;
} Fila;

/* Deixa a fila vazia (inicio = fim = NULL). Chamar antes de qualquer outra operacao. */
void inicializar_fila(Fila *fila);

/* Retorna 1 se a fila esta vazia e 0 caso contrario. Ponteiro NULL conta como vazia. */
int esta_vazia_fila(const Fila *fila);

/*
 * Consulta o primeiro jogador (front/peek) sem remover: copia para *destino.
 * Retorna 1 se havia jogador (destino valido) e 0 se a fila estava vazia
 * ou os argumentos eram invalidos (destino nao e alterado). inicio e fim nao mudam.
 */
int peek_fila(const Fila *fila, Jogador *destino);

/* Insere sempre no fim. Retorna 1 em sucesso e 0 se faltar memoria ou fila for NULL. */
int inserir_fila(Fila *fila, Jogador jogador);

/*
 * Remove o no do inicio e copia o jogador para *removido (se removido nao for NULL).
 * Retorna 1 se removeu e 0 se a fila estava vazia.
 */
int remover_fila(Fila *fila, Jogador *removido);

/* Exibe do inicio ate o fim, sem alterar a fila. */
void exibir_fila(const Fila *fila);

/* Retorna a quantidade de jogadores na fila (0 se vazia). Nao altera a fila. */
int tamanho_fila(const Fila *fila);

/*
 * Grava somente os dados (Jogador) de cada no, do inicio ate o fim. Nunca grava ponteiros.
 * Retorna 1 em sucesso e 0 em falha (argumento invalido ou erro de arquivo).
 */
int salvar_fila(const Fila *fila, const char *caminho);

/*
 * Carrega a fila de um arquivo gravado por salvar_fila, inserindo cada registro no fim
 * (enqueue), o que preserva a ordem sem precisar inverter nada.
 * Le ate o ultimo registro completo (um registro final cortado e ignorado).
 * Retorna 1 se carregou, 0 se o arquivo nao existe e -1 em erro.
 * Em 0 e -1 a fila recebida nao e alterada. Em 1 o conteudo anterior e SUBSTITUIDO,
 * entao carregar de novo nunca duplica jogadores.
 */
int carregar_fila(Fila *fila, const char *caminho);

/* Remove e libera todos os nos. */
void liberar_fila(Fila *fila);

#endif

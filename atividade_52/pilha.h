#ifndef PILHA_H
#define PILHA_H

#define TAM_DESCRICAO 60

/* Dados de uma acao executada pelo atendente. */
typedef struct {
    int id;
    char descricao[TAM_DESCRICAO];
} Acao;

/* No da pilha: guarda uma acao e aponta para o no de baixo. */
typedef struct No {
    Acao acao;
    struct No *proximo;
} No;

/* A pilha so precisa conhecer o topo. */
typedef struct {
    No *topo;
} Pilha;

/* Deixa a pilha vazia (topo = NULL). Chamar antes de qualquer outra operacao. */
void inicializar_pilha(Pilha *pilha);

/* Insere no topo. Retorna 1 em sucesso e 0 se faltar memoria. */
int push(Pilha *pilha, Acao acao);

/*
 * Remove o topo e copia a acao para *removida (se removida nao for NULL).
 * Retorna 1 se removeu e 0 se a pilha estava vazia.
 */
int pop(Pilha *pilha, Acao *removida);

/* Exibe do topo ate a base, sem alterar a pilha. */
void exibir_pilha(const Pilha *pilha);

/* Remove e libera todos os nos. */
void liberar_pilha(Pilha *pilha);

#endif

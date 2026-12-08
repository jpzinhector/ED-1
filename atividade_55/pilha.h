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

/* Retorna 1 se a pilha esta vazia e 0 caso contrario. Ponteiro NULL conta como vazia. */
int esta_vazia(const Pilha *pilha);

/*
 * Consulta o topo sem remover nada: copia a acao para *destino.
 * Retorna 1 se havia acao (destino valido) e 0 se a pilha estava vazia
 * ou os argumentos eram invalidos (destino nao e alterado).
 */
int peek(const Pilha *pilha, Acao *destino);

/* Retorna a quantidade de acoes na pilha (0 se vazia). Nao altera a pilha. */
int tamanho_pilha(const Pilha *pilha);

/* Exibe do topo ate a base, sem alterar a pilha. */
void exibir_pilha(const Pilha *pilha);

/*
 * Inverte a ordem da pilha reencadeando os proprios nos (sem malloc/free).
 * Nenhum no e perdido ou duplicado; o antigo topo vira a base.
 */
void inverter_pilha(Pilha *pilha);

/*
 * Grava somente os dados (Acao) de cada no, do topo ate a base. Nunca grava ponteiros.
 * Retorna 1 em sucesso e 0 em falha (argumento invalido ou erro de arquivo).
 */
int salvar_pilha(const Pilha *pilha, const char *caminho);

/*
 * Carrega a pilha de um arquivo gravado por salvar_pilha, restaurando a ordem original.
 * Le ate a ultima acao completa (um registro final cortado e ignorado).
 * Retorna 1 se carregou, 0 se o arquivo nao existe e -1 em erro.
 * Em 0 e -1 a pilha recebida nao e alterada. Em 1 o conteudo anterior e substituido.
 */
int carregar_pilha(Pilha *pilha, const char *caminho);

/* Remove e libera todos os nos. */
void liberar_pilha(Pilha *pilha);

#endif

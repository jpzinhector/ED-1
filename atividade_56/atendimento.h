#ifndef ATENDIMENTO_H
#define ATENDIMENTO_H

#include "fila.h"
#include "pilha.h"

/*
 * Confirma o atendimento do primeiro jogador da fila: remove-o da fila e empilha
 * uma Acao com o id informado descrevendo o atendimento concluido.
 * Copia o jogador atendido para *atendido (se nao for NULL).
 *
 * Retorna 1 em sucesso, 0 se a fila estava vazia e -1 se faltou memoria.
 * Em 0 e -1 a fila e a pilha ficam exatamente como estavam.
 */
int concluir_atendimento(Fila *fila, Pilha *pilha, int id_acao, Jogador *atendido);

#endif

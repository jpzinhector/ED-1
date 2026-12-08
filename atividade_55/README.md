# Atividade 55 - Fila encadeada de jogadores (FIFO)

Parte da atividade 54 (pilha, inversão e arquivo mantidos) e acrescenta ao mesmo programa uma fila de jogadores aguardando suporte. Quem chega primeiro é atendido primeiro: insere-se no fim e remove-se no início.

| Arquivo    | Papel                                                          |
|------------|----------------------------------------------------------------|
| `fila.h`   | Tipos `Jogador`, `NoFila`, `Fila` e protótipos                 |
| `fila.c`   | Implementação das operações da fila                            |
| `pilha.h` / `pilha.c` | Pilha de ações (atividade 54, sem alterações)       |
| `main.c`   | Menu com histórico (pilha) e fila de suporte                   |
| `testes.c` | Testes da pilha e da fila                                      |

## Como compilar e executar

```bash
gcc -Wall -Wextra -std=c99 -pedantic main.c pilha.c fila.c -o suporte
./suporte

gcc -Wall -Wextra -std=c99 -pedantic testes.c pilha.c fila.c -o testes
./testes
```

## Pilha x fila

```
Pilha (LIFO)   push e pop no topo:        topo -> [3] -> [2] -> [1] -> NULL
Fila  (FIFO)   insere no fim, remove no inicio:
               inicio -> [1] -> [2] -> [3] -> NULL     fim aponta para [3]
```

A fila guarda `inicio` e `fim`: sem o `fim`, inserir exigiria percorrer toda a lista; com ele, inserir e remover custam O(1).

## As três situações da fila

| Situação          | Inserir no fim                                            | Remover do início                                      |
|-------------------|-----------------------------------------------------------|--------------------------------------------------------|
| Vazia             | `inicio` e `fim` passam a apontar para o novo nó          | retorna `0`, nada muda                                 |
| Um elemento       | o antigo único nó aponta para o novo; `fim` avança        | `inicio` vira `NULL` e **`fim` também vira `NULL`**    |
| Vários elementos  | `fim->proximo = novo` e `fim = novo`; `inicio` não muda   | `inicio` avança; `fim` não muda                        |

Se o `fim` não fosse zerado ao esvaziar a fila, ele ficaria apontando para um nó já liberado (ponteiro pendente).

## Retorno das operações

| Função         | `1`                  | `0`                                         |
|----------------|----------------------|---------------------------------------------|
| `inserir_fila` | inseriu no fim       | sem memória ou fila `NULL`                  |
| `remover_fila` | removeu o início     | fila vazia (o destino não é alterado)       |
| `esta_vazia_fila` | fila vazia (ou `NULL`) | fila com pelo menos um jogador          |

## Mapa dos requisitos no código

| Requisito / conceito                              | Onde está                    |
|---------------------------------------------------|------------------------------|
| Jogador                                           | `fila.h` linhas 7-10         |
| Nó                                                | `fila.h` linhas 13-16        |
| Fila (`inicio` e `fim`)                           | `fila.h` linhas 19-22        |
| `inicio` e `fim` iniciam com `NULL`               | `fila.c` linhas 5-9          |
| Inserir sempre no fim                             | `fila.c` linhas 16-44        |
| Transição vazia -> um elemento                    | `fila.c` linhas 33-35        |
| Encadear no antigo último (vários elementos)      | `fila.c` linha 38            |
| Remover e liberar o nó inicial                    | `fila.c` linhas 46-71        |
| `fim = NULL` ao remover o último                  | `fila.c` linhas 64-66        |
| Exibir do início ao fim sem alterar               | `fila.c` linhas 73-83        |
| Menu: entrar na fila                              | `main.c` linhas 86-102       |
| Menu: atender (usa o retorno de `remover_fila`)   | `main.c` linhas 104-113      |
| Menu: opções 8, 9 e 10                            | `main.c` linhas 175-177      |
| Teste: fila vazia                                 | `testes.c` linhas 258-274    |
| Teste: um elemento (inclui `fim == NULL`)         | `testes.c` linhas 276-301    |
| Teste: vários elementos (ordem FIFO)              | `testes.c` linhas 303-343    |

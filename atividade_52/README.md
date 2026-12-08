# Atividade 52 - Pilha encadeada de ações (LIFO)

Um atendente mantém o histórico das ações recentes. A última ação executada é a primeira a ser consultada ou removida.

| Arquivo   | Papel                                          |
|-----------|------------------------------------------------|
| `pilha.h` | Tipos `Acao`, `No`, `Pilha` e protótipos       |
| `pilha.c` | Implementação das operações da pilha           |
| `main.c`  | Testes: pilha vazia, um e vários elementos     |

## Como compilar e executar

```bash
gcc -Wall -Wextra -std=c99 -pedantic main.c pilha.c -o pilha_app
./pilha_app
```

## Mapa dos requisitos no código

| Requisito / conceito                        | Onde está            |
|---------------------------------------------|----------------------|
| Dados da ação (`Acao`)                      | `pilha.h` linhas 7-10  |
| Nó (`No`)                                   | `pilha.h` linhas 13-16 |
| Pilha (`Pilha`)                             | `pilha.h` linhas 19-21 |
| Topo inicia com `NULL`                      | `pilha.c` linhas 5-8   |
| `push`: aloca o nó e trata falha            | `pilha.c` linhas 12-17 |
| `push`: encadeia e atualiza o topo          | `pilha.c` linhas 23-26 |
| `pop`: retorna 0 se a pilha está vazia      | `pilha.c` linhas 33-35 |
| `pop`: atualiza o topo e libera o nó        | `pilha.c` linhas 45-49 |
| Exibição sem alterar a pilha                | `pilha.c` linhas 54-67 |
| Liberação de todos os nós                   | `pilha.c` linhas 69-73 |
| Teste: pilha vazia                          | `main.c` linhas 30-41  |
| Teste: um elemento                          | `main.c` linhas 43-59  |
| Teste: vários elementos                     | `main.c` linhas 61-91  |

## Retorno do `pop`

| Retorno | Significado                                              |
|---------|----------------------------------------------------------|
| `1`     | Removeu o topo; os dados foram copiados para `removida`  |
| `0`     | Pilha vazia; `removida` não é alterada                   |

## Exemplo

Inserindo 1, 2 e 3, a exibição e as remoções seguem a ordem 3, 2, 1:

```
topo -> [3] -> [2] -> [1] -> NULL
```

Cada `push` e cada `pop` custam O(1); a exibição custa O(n).

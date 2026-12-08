# Atividade 53 - Consulta ao topo da pilha (`esta_vazia` e `peek`)

Parte da atividade 52 (todas as operações foram mantidas) e acrescenta:

- `esta_vazia`: resposta única para "a pilha está vazia?";
- `peek`: copia a ação do topo sem removê-la;
- `tamanho_pilha`: usada para provar que o `peek` não altera a pilha;
- um menu que informa se há ação para desfazer e qual seria.

| Arquivo    | Papel                                                    |
|------------|----------------------------------------------------------|
| `pilha.h`  | Tipos e protótipos (inclui as novas funções)             |
| `pilha.c`  | Implementação das operações                              |
| `main.c`   | Menu interativo do histórico do atendente                |
| `testes.c` | Testes: pilha vazia, um elemento e vários elementos      |

## Como compilar e executar

```bash
gcc -Wall -Wextra -std=c99 -pedantic main.c pilha.c -o historico
./historico

gcc -Wall -Wextra -std=c99 -pedantic testes.c pilha.c -o testes
./testes
```

## Retornos

| Função          | `1`                                  | `0`                                                       |
|-----------------|--------------------------------------|-----------------------------------------------------------|
| `esta_vazia`    | pilha vazia (ou `NULL`)              | pilha com pelo menos uma ação                             |
| `peek`          | ação copiada para `destino`          | pilha vazia ou `destino` NULL; `destino` não é alterado   |
| `pop`           | topo removido                        | pilha vazia                                               |

## Mapa dos requisitos no código

| Requisito / conceito                              | Onde está                          |
|---------------------------------------------------|------------------------------------|
| Protótipos de `esta_vazia`, `peek`, `tamanho_pilha` | `pilha.h` (ver abaixo)           |
| `esta_vazia` (resultado inequívoco)               | `pilha.c` linhas 10-13             |
| `peek` (copia sem mexer em ponteiros)             | `pilha.c` linhas 15-24             |
| `peek` distingue dado válido de falha (1 / 0)     | `pilha.c` linhas 17-19 e 23        |
| `tamanho_pilha`                                   | `pilha.c` linhas 26-38             |
| `esta_vazia` reutilizada em `peek`                | `pilha.c` linha 17                 |
| `esta_vazia` reutilizada em `pop`                 | `pilha.c` linha 63                 |
| `esta_vazia` reutilizada em `exibir_pilha`        | `pilha.c` linha 85                 |
| Operações da atividade 52 mantidas                | `pilha.c`: `push` 40, `pop` 61, `exibir_pilha` 84, `liberar_pilha` 99 |
| Menu: ver a ação a desfazer (usa `peek`)          | `main.c` linhas 56-65              |
| Menu: desfazer (usa o retorno de `pop`)           | `main.c` linhas 67-75              |
| Menu: contagem do histórico (`tamanho_pilha`)     | `main.c` linha 86                  |
| Teste: pilha vazia                                | `testes.c` linhas 27-45            |
| Teste: um elemento                                | `testes.c` linhas 47-63            |
| Teste: vários elementos + comparação antes/depois | `testes.c` linhas 65-104           |

# Atividade 56 - Próximo da fila (`peek_fila`) e atendimento confirmado

Parte da atividade 55 (pilha, arquivo e fila mantidos) e acrescenta:

- `peek_fila` (front): informa o próximo jogador sem retirá-lo da fila;
- `concluir_atendimento`: remove o jogador da fila **e** empilha o registro do atendimento;
- no menu, o atendente vê o próximo jogador e só depois confirma.

`esta_vazia_fila` (atividade 55) é reutilizada por `peek_fila`, `remover_fila` e `exibir_fila`.

| Arquivo          | Papel                                                        |
|------------------|--------------------------------------------------------------|
| `fila.h/.c`      | Fila, agora com `peek_fila`                                  |
| `pilha.h/.c`     | Pilha de ações (sem alterações)                              |
| `atendimento.h/.c` | Conecta as duas estruturas: `concluir_atendimento`         |
| `main.c`         | Menu com confirmação do atendimento                          |
| `testes.c`       | Testes da pilha, da fila, do `peek_fila` e do atendimento    |

## Como compilar e executar

```bash
gcc -Wall -Wextra -std=c99 -pedantic main.c pilha.c fila.c atendimento.c -o suporte
./suporte

gcc -Wall -Wextra -std=c99 -pedantic testes.c pilha.c fila.c atendimento.c -o testes
./testes
```

## Fluxo do atendimento

```
1. peek_fila         -> mostra "Proximo jogador: [1] Ana"   (fila intacta)
2. confirmacao (s/n) -> n: cancela, o jogador continua na fila
3. s: concluir_atendimento
      peek_fila  -> copia o jogador
      push       -> registra "Atendeu jogador 1: Ana" na pilha
      remover_fila (dequeue) -> so aqui o jogador sai da fila
4. mostra a nova fila e o novo topo da pilha
```

A ordem interna (empilhar antes de remover) evita perder o jogador se faltar memória no `push`: nesse caso a fila e a pilha continuam como estavam.

## Retornos

| Função                 | Retorno                                                                        |
|------------------------|--------------------------------------------------------------------------------|
| `peek_fila`            | `1` copiou o primeiro; `0` fila vazia ou argumento inválido (destino intacto)  |
| `concluir_atendimento` | `1` concluído; `0` fila vazia; `-1` sem memória (fila e pilha intactas)        |

## Mapa dos requisitos no código

| Requisito / conceito                                   | Onde está                          |
|--------------------------------------------------------|------------------------------------|
| Consultar o primeiro sem mexer em `inicio`/`fim`       | `fila.c` linhas 16-25              |
| Falha segura em fila vazia (retorna 0, destino intacto)| `fila.c` linhas 17-19              |
| Verificação de fila vazia reutilizada                  | `fila.c` linha 18                  |
| Mostrar o próximo antes da confirmação                 | `main.c` linhas 117-129            |
| Dequeue somente após confirmar                         | `main.c` linhas 131-138            |
| Criar o registro do atendimento                        | `atendimento.c` linhas 14-16       |
| Empilhar o registro                                    | `atendimento.c` linhas 22-24       |
| Remover da fila (dequeue)                              | `atendimento.c` linhas 27-30       |
| Demonstrar nova fila e novo topo da pilha              | `main.c` linhas 146-151            |
| Menu: ver próximo sem retirar (opção 11)               | `main.c` linhas 106-115 e 216      |
| Teste: `peek_fila` (vazia, um, vários, antes/depois)   | `testes.c` linhas 346-381          |
| Teste: atendimento (fila + pilha)                      | `testes.c` linhas 383-433          |

# Atividade 54 - Inversão da pilha e persistência em arquivo binário

Parte da atividade 53 (todas as operações foram mantidas) e acrescenta:

- `inverter_pilha`: reencadeia os próprios nós, sem `malloc`/`free`;
- `salvar_pilha`: grava só os dados de cada ação (nunca os ponteiros);
- `carregar_pilha`: lê o arquivo e restaura a ordem que existia no salvamento.

| Arquivo    | Papel                                                       |
|------------|-------------------------------------------------------------|
| `pilha.h`  | Tipos e protótipos                                          |
| `pilha.c`  | Implementação das operações                                 |
| `main.c`   | Menu: carrega ao iniciar, salva ao sair                     |
| `testes.c` | Testes de pilha, inversão, arquivo e inversão do `push`     |

## Como compilar e executar

```bash
gcc -Wall -Wextra -std=c99 -pedantic main.c pilha.c -o historico
./historico

gcc -Wall -Wextra -std=c99 -pedantic testes.c pilha.c -o testes
./testes
```

## Por que o `push` inverte a ordem na leitura

O arquivo é gravado do topo até a base. Ao ler, cada `push` coloca a ação lida no topo:

```
arquivo:  [3] [2] [1]        (topo ... base)
push(3):  topo -> 3
push(2):  topo -> 2 -> 3
push(1):  topo -> 1 -> 2 -> 3     <- invertida
```

Correção: depois da leitura, `inverter_pilha` devolve `topo -> 3 -> 2 -> 1`.

## Como a inversão funciona (sem perder nem duplicar nós)

```
antes:   topo -> [3] -> [2] -> [1] -> NULL
depois:  topo -> [1] -> [2] -> [3] -> NULL
```

Três ponteiros (`anterior`, `atual`, `seguinte`): `seguinte` guarda o elo antes de ele ser trocado, e cada nó passa a apontar para o anterior. São os mesmos nós, só reencadeados.

## Retornos

| Função           | Retorno                                                                 |
|------------------|-------------------------------------------------------------------------|
| `salvar_pilha`   | `1` salvou; `0` falha (argumento inválido ou erro de arquivo)           |
| `carregar_pilha` | `1` carregou; `0` arquivo não existe; `-1` erro (pilha não é alterada)  |

Em `0` e `-1` a pilha recebida continua como estava; no programa ela já começa vazia, então um arquivo inexistente resulta em pilha vazia.

## Mapa dos requisitos no código

| Requisito / conceito                                  | Onde está                      |
|-------------------------------------------------------|--------------------------------|
| Inversão por reencadeamento                           | `pilha.c` linhas 100-119       |
| Gravar só os dados (cópia zerada, sem `proximo`)      | `pilha.c` linhas 141-147       |
| Verificar `fopen`/`fwrite`/`fclose` ao salvar         | `pilha.c` linhas 130, 145, 151 |
| Arquivo inexistente: retorna 0, pilha intacta         | `pilha.c` linhas 167-170       |
| Ler até a última leitura completa (`fread` == 1)      | `pilha.c` linha 176            |
| Verificar erro de leitura (`ferror`)                  | `pilha.c` linhas 183-185       |
| Correção da inversão causada pelo `push`              | `pilha.c` linha 198            |
| Só substitui a pilha se a leitura deu certo           | `pilha.c` linhas 188-202       |
| Menu: carregar ao iniciar                             | `main.c` linha 123             |
| Menu: ordem cronológica (inverte, exibe, inverte)     | `main.c` linhas 82-87          |
| Menu: salvar / carregar                               | `main.c` linhas 89-115         |
| Teste: inversão (vazia, 1 elemento, vários, nós)      | `testes.c` linhas 128-161      |
| Teste: arquivo (inexistente, ida e volta, truncado)   | `testes.c` linhas 163-217      |
| Teste: inversão causada pelo `push`                   | `testes.c` linhas 219-243      |

Os testes das atividades anteriores (pilha vazia, um e vários elementos) continuam em `testes.c`.

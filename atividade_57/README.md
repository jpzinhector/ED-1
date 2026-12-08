# Atividade 57 - Gerenciador de suporte completo (pilha + fila + persistência)

Versão final do gerenciador. Parte da atividade 56 (todas as operações mantidas) e acrescenta:

- `salvar_fila` / `carregar_fila`: a fila sobrevive a reinicializações, na mesma ordem;
- um único menu com cadastro, consulta, atendimento, auditoria, salvar e carregar;
- salvamento ao sair e liberação completa de pilha e fila.

| Arquivo            | Papel                                                          |
|--------------------|----------------------------------------------------------------|
| `fila.h/.c`        | Fila, agora com `salvar_fila` e `carregar_fila`                |
| `pilha.h/.c`       | Pilha de ações, com inversão e persistência (atividade 54)     |
| `atendimento.h/.c` | `concluir_atendimento`: tira da fila e empilha o registro      |
| `main.c`           | Menu único e estrutura `Sistema` com todo o estado             |
| `testes.c`         | Testes de pilha, fila, atendimento e persistência              |

## Como compilar e executar

```bash
gcc -Wall -Wextra -std=c99 -pedantic main.c pilha.c fila.c atendimento.c -o suporte
./suporte

gcc -Wall -Wextra -std=c99 -pedantic testes.c pilha.c fila.c atendimento.c -o testes
./testes
```

## Arquivos gerados

| Arquivo          | Conteúdo                                                                   |
|------------------|----------------------------------------------------------------------------|
| `fila.bin`       | Só os dados de cada jogador, do início ao fim (`sizeof(Jogador)` por registro) |
| `historico.bin`  | Só os dados de cada ação, do topo à base                                   |
| `contadores.bin` | Próximo id de ação e de jogador, para os ids não se repetirem após reiniciar |

Nenhum ponteiro é gravado: o encadeamento é reconstruído ao carregar.

## Fila: não precisa inverter

```
fila.bin:   [Ana] [Bia] [Caio]       (inicio ... fim)
enqueue(Ana)   inicio -> Ana
enqueue(Bia)   inicio -> Ana -> Bia
enqueue(Caio)  inicio -> Ana -> Bia -> Caio    <- mesma ordem
```

Na pilha, cada `push` coloca o registro lido no topo, o que inverte a ordem e exige `inverter_pilha`. Na fila, cada `enqueue` entra no fim, e a ordem se mantém sozinha.

## Carregar repetido não duplica

`carregar_fila` lê para uma fila temporária e, só se a leitura terminar bem, libera a fila atual e assume os nós lidos. O conteúdo é **substituído**, nunca somado. Com arquivo inexistente (`0`) ou erro (`-1`), a fila atual não é alterada.

## Retornos

| Função           | Retorno                                                                    |
|------------------|----------------------------------------------------------------------------|
| `salvar_fila`    | `1` salvou; `0` falha (argumento inválido ou erro de arquivo)              |
| `carregar_fila`  | `1` carregou; `0` arquivo não existe; `-1` erro (fila não é alterada)      |

## Menu

```
-- Fila e atendimento --        -- Historico de acoes --                 -- Persistencia --
 1 Cadastrar jogador             5 Registrar acao manual                 10 Salvar tudo
 2 Consultar proximo             6 Consultar ultima acao                 11 Carregar tudo
 3 Atender (confirmacao)         7 Desfazer ultima acao                   0 Sair
 4 Exibir fila                   8 Auditar (mais recente primeiro)
                                 9 Auditar (cronologica)
```

Ao iniciar, o programa carrega os arquivos; se não existirem, começa com pilha e fila vazias. Ao sair (opção 0), pergunta se deve salvar e, em seguida, libera todos os nós da pilha e da fila. Se a entrada terminar (fim do arquivo/EOF), salva sem perguntar.

## Mapa dos requisitos no código

| Requisito / conceito                                   | Onde está                       |
|--------------------------------------------------------|---------------------------------|
| Gravar só os dados (cópia zerada, sem `proximo`)       | `fila.c` linhas 125-128         |
| Percorrer do início ao fim ao gravar                   | `fila.c` linhas 123-133         |
| Verificar `fopen`/`fwrite`/`fclose` ao salvar          | `fila.c` linhas 118, 130, 136   |
| Arquivo inexistente: retorna 0, fila intacta           | `fila.c` linhas 152-155         |
| Carregar cada registro por enqueue                     | `fila.c` linhas 161-167         |
| Ler até o último registro completo (`fread` == 1)      | `fila.c` linha 161              |
| Verificar erro de leitura (`ferror`)                   | `fila.c` linhas 168-170         |
| Substituir (não somar) ao carregar                     | `fila.c` linhas 177-182         |
| Estado único do sistema                                | `main.c` linhas 13-18           |
| Menu único                                             | `main.c` linhas 47-68           |
| Cadastrar / consultar / atender                        | `main.c` linhas 70-134          |
| Auditar (histórico e ordem cronológica)                | `main.c` linhas 173-179 e 8/9 do `switch` |
| Salvar tudo / carregar tudo                            | `main.c` linhas 236-278         |
| Salvar antes de sair e liberar pilha e fila            | `main.c` linhas 282-304         |
| Iniciar vazio quando os arquivos não existem           | `main.c` linhas 306-322         |
| Teste: persistência da fila                            | `testes.c` linhas 437-494       |

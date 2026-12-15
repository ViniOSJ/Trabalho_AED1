# Pilhas em C — Exercícios 1 e 2

| Exercício | Tipo de pilha                        | Pasta  | Destaque                                                  |
|-----------|--------------------------------------|--------|-----------------------------------------------------------|
| **1**     | **Estática** (vetor, máx. 10)        | `ex1/` | `push`, `pop`, `transferirPilha` com pilha auxiliar       |
| **2**     | **Dinâmica** (lista encadeada)       | `ex2/` | `push`, `pop`, `removerOcorrencias`, contagem de elementos |

---

## 0. Antes de tudo (vale para os dois exercícios)

### Organização das pastas

Os dois exercícios usam **os mesmos nomes de arquivo** (`pilha.h`, `pilha.c`, `main.c`), mas
são implementações **diferentes**. Por isso cada um precisa ficar na **sua própria pasta**:

```
projeto/
├── README.md
├── ex1/
│   ├── pilha.h
│   ├── pilha.c
│   └── main.c
└── ex2/
    ├── pilha.h
    ├── pilha.c
    └── main.c
```

Em cada pasta, os três arquivos devem ter exatamente esses nomes, porque o `main.c` faz
`#include "pilha.h"`. Não misture arquivos de um exercício com os do outro.

### Requisitos

Um compilador C (`gcc` ou `clang`).

- **Linux (Ubuntu/Debian):** `sudo apt install build-essential`
- **macOS:** `xcode-select --install`
- **Windows:** instale o [MSYS2](https://www.msys2.org/) ou o MinGW-w64 para ter o `gcc`.
  Alternativamente, use o WSL (Ubuntu) e siga as instruções de Linux.

Confira com: `gcc --version`

---

# EXERCÍCIO 1 — Pilha estática (`ex1/`)

Pilha estática implementada com vetor, capacidade máxima de **10 elementos inteiros**, com
`push`, `pop`, impressão sem modificar a pilha e a função `transferirPilha()`, que usa uma
pilha auxiliar e preserva a ordem original dos elementos.

## 1.1 Arquivos

| Arquivo    | Função                                                              |
|------------|---------------------------------------------------------------------|
| `pilha.h`  | Interface: declarações das funções (a struct `Pilha` é opaca).      |
| `pilha.c`  | Implementação da pilha e da `transferirPilha`.                      |
| `main.c`   | Programa de teste com menu interativo.                              |

## 1.2 Compilar

Abra o terminal **dentro da pasta `ex1/`** e rode:

```bash
gcc -Wall -Wextra -std=c99 -o pilha_ex1 main.c pilha.c
```

- É **obrigatório** listar `main.c` **e** `pilha.c`. Compilar só o `main.c` gera erros
  `undefined reference to 'criar_pilha'`, porque as funções ficam no `pilha.c`.
- Compilou certo quando **não aparece nenhuma mensagem** e surge o arquivo `pilha_ex1`
  (`pilha_ex1.exe` no Windows).

> Em IDEs (Code::Blocks, CLion, Visual Studio...), crie um projeto e adicione os **três
> arquivos** a ele.

## 1.3 Executar

```bash
./pilha_ex1          # Linux / macOS
.\pilha_ex1.exe      # Windows (PowerShell/CMD)
```

O programa trabalha com **duas pilhas**: a **principal** (opções 1–7) e a de **destino**
(opções 9–10), usada para testar a transferência.

```
========== MENU PILHA ==========
1 - Empilhar elemento
2 - Desempilhar elemento
3 - Consultar topo
4 - Imprimir pilha
5 - Verificar tamanho
6 - Verificar se esta vazia
7 - Verificar se esta cheia
8 - Transferir pilha para a pilha de destino
9 - Empilhar na pilha de destino
10 - Imprimir pilha de destino
0 - Sair
================================
```

| Opção | O que faz                                                                        |
|-------|----------------------------------------------------------------------------------|
| 1     | Empilha um valor na pilha principal (recusa se estiver cheia).                   |
| 2     | Remove e mostra o topo da pilha principal.                                       |
| 3     | Mostra o topo **sem** remover.                                                   |
| 4     | Imprime a pilha principal do topo para a base, sem alterá-la.                    |
| 5     | Mostra quantos elementos há na pilha principal.                                  |
| 6     | Informa se a pilha principal está vazia.                                         |
| 7     | Informa se a pilha principal está cheia (10 elementos).                          |
| 8     | Transfere **todos** os elementos da principal para o destino (via auxiliar).     |
| 9     | Empilha um valor direto na pilha de destino (serve para enchê-la nos testes).    |
| 10    | Imprime a pilha de destino.                                                      |
| 0     | Sai (libera a memória das duas pilhas).                                          |

> Digitar uma **letra** onde se espera um número encerra o programa com
> `Entrada invalida!`. Um número que não existe no menu mostra `Opcao invalida!` e continua.

## 1.4 Roteiro de testes

Digite as opções **na ordem indicada** (cada entrada seguida de Enter). As saídas abaixo estão
resumidas: o menu, que reaparece a cada rodada, foi omitido.

### Teste 1 — Operações básicas

| Digite                                       | Esperado                                         |
|----------------------------------------------|--------------------------------------------------|
| `2`                                          | `Pilha vazia!` (pop em pilha vazia)              |
| `1` `10`, `1` `20`, `1` `30`                 | `Elemento inserido com sucesso!` (3 vezes)       |
| `3`                                          | `Elemento do topo: 30`                           |
| `5`                                          | `Tamanho da pilha: 3`                            |
| `4`                                          | imprime `\|30\|`, `\|20\|`, `\|10\|` (topo primeiro)|
| `2`, `2`                                     | `Elemento removido: 30`, depois `Elemento removido: 20` |
| `5`                                          | `Tamanho da pilha: 1`                            |

### Teste 2 — Pilha cheia (limite de 10)

Empilhe os valores `1` a `10` (opção `1`, dez vezes) e depois tente um 11º.

| Digite                | Esperado                                        |
|-----------------------|-------------------------------------------------|
| 11º `1` + valor       | `Nao foi possivel inserir (pilha cheia)!`       |
| `7`                   | `A pilha esta cheia!`                           |
| `5`                   | `Tamanho da pilha: 10`                          |

### Teste 3 — Transferência preservando a ordem

Comece com o programa **recém-aberto** (pilhas vazias).

| Digite                                | Esperado                                         |
|---------------------------------------|--------------------------------------------------|
| `1` `1`, `1` `2`, `1` `3`             | principal = 1, 2, 3 (topo = 3)                   |
| `9` `99`                              | `Elemento inserido no destino!`                  |
| `8`                                   | `Transferencia concluida!`                       |
| `4`                                   | `Pilha vazia` (a principal foi esvaziada)        |
| `10`                                  | `\|3\|`, `\|2\|`, `\|1\|`, `\|99\|`              |

O destino fica com `3, 2, 1` por cima do `99`: a **ordem original foi preservada** e o que já
estava no destino continua por baixo.

### Teste 4 — Destino sem capacidade (nada deve mudar)

Comece com o programa **recém-aberto**.

| Digite                                          | Esperado                                          |
|-------------------------------------------------|---------------------------------------------------|
| `1` `1`, `1` `2`, `1` `3`                       | principal = 1, 2, 3                               |
| `9` + valor, **8 vezes** (valores 1 a 8)        | destino com 8 elementos (restam 2 vagas)          |
| `8`                                             | `Transferencia cancelada: destino sem capacidade (nenhuma pilha foi alterada).` |
| `4`                                             | principal continua `\|3\|`, `\|2\|`, `\|1\|`     |
| `10`                                            | destino continua com os 8 elementos (`\|8\|` ... `\|1\|`) |

### Verificação automática (opcional, Linux/macOS/WSL)

Roda o Teste 3 sem digitar nada, mostrando só as linhas que começam com `|`:

```bash
printf '1\n1\n1\n2\n1\n3\n9\n99\n8\n10\n0\n' | ./pilha_ex1 | grep '^|'
```

Saída esperada (exatamente estas 4 linhas):

```
|3|
|2|
|1|
|99|
```

## 1.5 Como a `transferirPilha(origem, destino)` funciona

```
origem: topo -> 3, 2, 1          aux: (vazia)          destino: topo -> 99
```

1. **Valida:** ponteiros `NULL` ou `origem == destino` → retorna `0`, nada muda.
2. **Confere a capacidade antes de tocar em qualquer pilha:** se
   `tamanho(origem) > capacidade(destino) - tamanho(destino)` → retorna `0`, nada muda.
3. **Cria a pilha auxiliar:** se faltar memória → retorna `-1`, nada muda.
4. **origem → auxiliar:** desempilha tudo da origem e empilha na auxiliar (a ordem **inverte**:
   a auxiliar fica `1, 2, 3` do topo para a base).
5. **auxiliar → destino:** desempilha tudo da auxiliar e empilha no destino (**inverte de novo**,
   restaurando a ordem original: o destino fica `3, 2, 1, 99`).
6. **Destrói a auxiliar** (sem vazamento de memória).

| Retorno | Significado                                                         |
|---------|---------------------------------------------------------------------|
| `1`     | Transferência concluída.                                            |
| `0`     | Argumentos inválidos ou destino sem capacidade. Nada foi alterado.  |
| `-1`    | Falha ao alocar a pilha auxiliar. Nada foi alterado.                |

---

# EXERCÍCIO 2 — Pilha dinâmica de tarefas (`ex2/`)

Pilha implementada com **lista encadeada**, sem limite de capacidade (só a memória do
computador). Cada elemento é um número inteiro **positivo** que identifica uma tarefa. Inclui
`push`, `pop`, `removerOcorrencias()` e a contagem de elementos sem variável global.

## 2.1 Arquivos

| Arquivo    | Função                                                                                  |
|------------|-----------------------------------------------------------------------------------------|
| `pilha.h`  | Interface: declarações e significado dos retornos (a struct `Pilha` é opaca).           |
| `pilha.c`  | Implementação: struct do nó, `push`, `pop`, `removerOcorrencias`, `tamanho`, `destruir`. |
| `main.c`   | Programa de teste com menu interativo.                                                  |

## 2.2 Compilar

Abra o terminal **dentro da pasta `ex2/`** e rode:

```bash
gcc -Wall -Wextra -std=c99 -o pilha_ex2 main.c pilha.c
```

Assim como no exercício 1, é preciso listar `main.c` **e** `pilha.c`. Compilou certo quando
não aparece nenhuma mensagem e surge o arquivo `pilha_ex2` (`pilha_ex2.exe` no Windows).

## 2.3 Executar

```bash
./pilha_ex2          # Linux / macOS
.\pilha_ex2.exe      # Windows (PowerShell/CMD)
```

```
===== MENU PILHA DE TAREFAS =====
1 - Empilhar tarefa
2 - Desempilhar tarefa
3 - Consultar topo
4 - Imprimir pilha
5 - Verificar tamanho
6 - Verificar se esta vazia
7 - Remover todas as ocorrencias de um valor
0 - Sair
=================================
```

| Opção | O que faz                                                                              |
|-------|----------------------------------------------------------------------------------------|
| 1     | Empilha uma tarefa (inteiro **positivo**). Recusa `0` e negativos.                     |
| 2     | Remove e mostra o topo.                                                                |
| 3     | Mostra o topo **sem** remover.                                                         |
| 4     | Imprime a pilha do topo para a base, sem alterá-la.                                    |
| 5     | Mostra quantos elementos há na pilha (contados percorrendo a lista).                   |
| 6     | Informa se a pilha está vazia.                                                         |
| 7     | Pede um valor e remove **todas** as ocorrências dele, em qualquer posição.             |
| 0     | Sai (libera todos os nós da memória).                                                  |

> Não existe a opção "pilha cheia": a pilha dinâmica não tem limite fixo.
> Digitar uma **letra** onde se espera um número encerra o programa com `Entrada invalida!`.

## 2.4 Roteiro de testes

Comece sempre com o programa **recém-aberto** (pilha vazia). O menu foi omitido das saídas.

### Teste 1 — Operações básicas e valores inválidos

| Digite                              | Esperado                                                 |
|-------------------------------------|----------------------------------------------------------|
| `2`                                 | `Pilha vazia!`                                           |
| `1` `0`                             | `Valor invalido! Use um inteiro positivo.`               |
| `1` `-3`                            | `Valor invalido! Use um inteiro positivo.`               |
| `1` `10`, `1` `20`                  | `Tarefa inserida com sucesso!` (2 vezes)                 |
| `3`                                 | `Tarefa do topo: 20`                                     |
| `5`                                 | `Tamanho da pilha: 2`                                    |
| `4`                                 | imprime `\|20\|`, `\|10\|` (topo primeiro)               |
| `2`, `2`, `2`                       | `Tarefa removida: 20`, `Tarefa removida: 10`, `Pilha vazia!` |

### Teste 2 — `removerOcorrencias` (o principal do exercício)

Empilhe, nesta ordem, os valores `5`, `3`, `5`, `7`, `5`, `2` (opção `1` seis vezes).

| Digite            | Esperado                                                                        |
|-------------------|---------------------------------------------------------------------------------|
| `4`               | `\|2\|`, `\|5\|`, `\|7\|`, `\|5\|`, `\|3\|`, `\|5\|` (topo = 2)                |
| `7` `5`           | `3 ocorrencia(s) de 5 removida(s)!`                                             |
| `4`               | `\|2\|`, `\|7\|`, `\|3\|` (os demais **na mesma ordem relativa**)              |
| `7` `99`          | `O valor 99 nao esta na pilha.` (nada muda)                                     |
| `7` `2`           | `1 ocorrencia(s) de 2 removida(s)!` (removeu o **topo**)                        |
| `4`               | `\|7\|`, `\|3\|`                                                                |
| `7` `3`           | `1 ocorrencia(s) de 3 removida(s)!` (removeu a **base**)                        |

Ou seja: o valor removido pode estar no topo, no meio, na base ou em todas essas posições ao
mesmo tempo, e os demais elementos nunca trocam de lugar.

### Teste 3 — Sem limite de capacidade

Empilhe os valores `1` a `20` (opção `1`, vinte vezes).

| Digite | Esperado                                           |
|--------|----------------------------------------------------|
| `5`    | `Tamanho da pilha: 20` (no exercício 1 o limite era 10) |
| `3`    | `Tarefa do topo: 20`                               |

### Teste 4 — Remover em pilha vazia

| Digite     | Esperado                          |
|------------|-----------------------------------|
| `7` `5`    | `O valor 5 nao esta na pilha.`    |

### Verificação automática (opcional, Linux/macOS/WSL)

Roda o Teste 2 até a primeira remoção, mostrando só as linhas que começam com `|`:

```bash
printf '1\n5\n1\n3\n1\n5\n1\n7\n1\n5\n1\n2\n7\n5\n4\n0\n' | ./pilha_ex2 | grep '^|'
```

Saída esperada (exatamente estas 3 linhas):

```
|2|
|7|
|3|
```

## 2.5 Como a pilha dinâmica funciona

Cada elemento é um **nó**, que guarda o valor e um ponteiro `prox` apontando para o nó
**de baixo**. A pilha guarda só o ponteiro `topo`:

```c
typedef struct No { int valor; struct No *prox; } No;
struct Pilha { No *topo; };
```

Pense numa pilha de pratos: o `prox` do prato de cima aponta para o prato logo abaixo dele, e
o `prox` do prato da base é `NULL`.

```
topo
  │
  ▼
[ 2 | •]──►[ 7 | •]──►[ 3 | •]──► NULL
```

| Operação              | Como funciona                                                                                   |
|-----------------------|-------------------------------------------------------------------------------------------------|
| `push_pilha`          | Aloca um nó, faz `novo->prox = topo` e depois `topo = novo`. Verifica se o `malloc` funcionou.  |
| `pop_pilha`           | Guarda o valor, faz `topo = topo->prox` e **libera** o nó removido (`free`).                    |
| `tamanho_pilha`       | Percorre a lista com um ponteiro **local** contando os nós. Sem variável global e sem alterar a pilha. |
| `removerOcorrencias`  | Usa um ponteiro para ponteiro (`No **atual`, começando em `&topo`). Ao achar o valor, faz `*atual = no->prox`, libera o nó e **não avança**; senão, avança. Remover o topo e remover do meio é o mesmo caso. |
| `destruir_pilha`      | Percorre a lista liberando **todos** os nós e, por fim, a própria pilha (sem vazamento).        |

### Retornos das funções

| Função                | `1`            | `0`                                         | `-1`                                  |
|-----------------------|----------------|---------------------------------------------|---------------------------------------|
| `push_pilha`          | inseriu        | pilha `NULL` ou valor `<= 0`                | falha de `malloc` (pilha inalterada)  |
| `pop_pilha`           | removeu        | pilha vazia ou argumento `NULL`             | —                                     |
| `removerOcorrencias`  | —              | nenhuma ocorrência encontrada               | pilha `NULL`                          |

`removerOcorrencias` retorna a **quantidade removida** (`n > 0` quando removeu algo).

---

# Extra: conferir vazamento de memória (opcional)

Compile com o AddressSanitizer (já inclui o detector de vazamentos) e rode normalmente, dentro
de `ex1/` ou `ex2/`:

```bash
gcc -g -fsanitize=address,undefined -o pilha_san main.c pilha.c
./pilha_san
```

Se houver vazamento ou acesso inválido à memória, o programa imprime um relatório de erro ao
encerrar. Sem mensagem nenhuma, está tudo certo. (Requer `gcc`/`clang` com suporte a
sanitizers, por exemplo em Linux ou macOS.)

---

# Problemas comuns

| Mensagem / sintoma                                   | Causa e solução                                                                 |
|------------------------------------------------------|---------------------------------------------------------------------------------|
| `fatal error: pilha.h: No such file or directory`    | `pilha.h` não está na mesma pasta do `main.c`, ou está com outro nome. Confira a seção 0. |
| `undefined reference to 'criar_pilha'` (e outras)    | Compilou só o `main.c`. Use `main.c pilha.c` juntos.                            |
| `undefined reference to 'transferirPilha'` ou `'removerOcorrencias'` | Misturou arquivos dos dois exercícios. Use cada exercício na sua pasta. |
| `Permission denied` ao rodar o programa              | Falta permissão: `chmod +x pilha_ex1` (ou `pilha_ex2`), ou a pasta não permite executar (copie para outra, como sua pasta pessoal). |
| `cannot execute binary file` / `Exec format error`   | Executável gerado em outro sistema. Apague-o e compile de novo.                 |
| `gcc: command not found`                             | Compilador não instalado (seção 0).                                             |
| Programa fecha logo ao digitar uma letra             | Comportamento esperado: entrada não numérica encerra com `Entrada invalida!`.   |
| Janela fecha rápido no Windows (duplo clique)        | Execute pelo terminal (PowerShell/CMD) para ver a saída.                        |

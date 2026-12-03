# Cadastro de Alunos em C

Programa de terminal em C para cadastrar alunos, guardar as notas e gerar um ranking da turma.
Os dados ficam num **arquivo binário** (`alunos.dat`), gravados direto como `struct`.

## O que ele faz

- Cadastrar, buscar por RA, listar, atualizar notas e remover alunos
- Calcula a média e diz se o aluno foi aprovado (média ≥ 5)
- Relatório com ranking por média, média da turma e % de aprovados
- Não deixa cadastrar RA repetido nem nota fora de 0 a 10

## Como rodar

Com `make`:

```bash
make cadastro
./cadastro

make testes      # compila e roda os testes
```

Sem `make` (Windows com MinGW, por exemplo):

```bash
gcc -Wall -Wextra -std=c99 -o cadastro main.c aluno.c
gcc -Wall -Wextra -std=c99 -o testes testes.c aluno.c -lm
```

Compila sem nenhum warning com `-Wall -Wextra -pedantic`, e os testes passam no valgrind sem vazamento de memória.

## Estrutura

```
aluno.h    # struct Aluno e os protótipos das funções
aluno.c    # regras e leitura/escrita do arquivo binário
main.c     # menu e leitura do teclado
testes.c   # testes com assert
Makefile
```

## Como funciona por dentro

### A struct

```c
typedef struct {
    int ra;
    char nome[60];
    char curso[40];
    float notas[3];
    int ativo;      // 1 = cadastrado, 0 = removido
} Aluno;
```

Todo registro tem o mesmo tamanho (`sizeof(Aluno)`), então o arquivo é uma sequência de blocos iguais.
O aluno número `i` começa no byte `i * sizeof(Aluno)`, e é isso que deixa pular direto pra ele com `fseek`.

### Arquivo binário

| Função | Pra que serve aqui |
|--------|--------------------|
| `fopen(arq, "a+b")` | cadastrar: lê pra checar o RA e grava no fim; cria o arquivo se não existir |
| `fopen(arq, "rb")` | buscar e listar: só leitura |
| `fopen(arq, "r+b")` | atualizar/remover: lê e escreve **sem apagar** o arquivo (`"w"` apagaria tudo) |
| `fwrite(&a, sizeof(Aluno), 1, f)` | grava a struct inteira de uma vez |
| `fread(&a, sizeof(Aluno), 1, f)` | lê uma struct; devolve 1 se leu, 0 se chegou no fim |
| `fseek(f, pos * sizeof(Aluno), SEEK_SET)` | pula pro registro `pos` |
| `fseek(f, 0, SEEK_END)` + `ftell(f)` | descobre o tamanho do arquivo (e daí quantos alunos tem) |

Para atualizar as notas, o programa acha a posição, faz `fseek`, lê, altera e faz **outro `fseek` pra voltar** antes do `fwrite`, porque o `fread` andou o cursor pra frente. Esquecer esse segundo `fseek` faz gravar por cima do aluno seguinte.

### Remoção lógica

Remover não apaga o registro do arquivo, só marca `ativo = 0`. As funções de busca e listagem pulam os inativos.
É mais simples e rápido que reescrever o arquivo inteiro. O lado ruim é que o arquivo só cresce.

### Ponteiros

- `calcular_media(const Aluno *a)` recebe o **endereço** da struct em vez de uma cópia. `a->notas` é o mesmo que `(*a).notas`. O `const` garante que a função não altera o aluno.
- `buscar_aluno(..., Aluno *saida)` devolve o resultado **por referência**: a função preenche a struct de quem chamou.
- `carregar_alunos(..., int *qtd)` devolve o vetor pelo `return` e a quantidade pelo ponteiro `qtd`.

### Memória dinâmica

`carregar_alunos` não sabe quantos alunos existem antes de abrir o arquivo, então usa `malloc(total * sizeof(Aluno))`.
Quem chama é responsável pelo `free()` depois de usar (ver `opcao_listar` e `opcao_relatorio` no `main.c`).

### Leitura do teclado

- `scanf("%d")` deixa o `\n` no buffer. Por isso existe `limpar_buffer()`, que senão o próximo `fgets` lê uma linha vazia.
- Nome e curso usam `fgets` porque `scanf("%s")` para no primeiro espaço ("Ana Souza" viraria só "Ana").
- `strcspn(destino, "\n")` acha o `\n` que o `fgets` guarda e troca por `\0`.

### Ordenação

O ranking usa **insertion sort** (feito à mão no `aluno.c`), do maior pra menor média.

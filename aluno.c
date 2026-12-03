#include <stdio.h>
#include <stdlib.h>
#include "aluno.h"

/* ---------- cálculos ---------- */

float calcular_media(const Aluno *a)
{
    float soma = 0;
    int i;
    for (i = 0; i < NUM_NOTAS; i++)
        soma += a->notas[i];      /* a->notas é o mesmo que (*a).notas */
    return soma / NUM_NOTAS;
}

const char *situacao(const Aluno *a)
{
    return calcular_media(a) >= MEDIA_APROVACAO ? "Aprovado" : "Reprovado";
}

int notas_validas(const float notas[])
{
    int i;
    for (i = 0; i < NUM_NOTAS; i++)
        if (notas[i] < 0 || notas[i] > 10)
            return 0;
    return 1;
}

/* ---------- arquivo ---------- */

/* procura o RA e devolve a posição do registro no arquivo (0, 1, 2...)
   ou -1 se não achar. Ignora os removidos. */
static long posicao_do_ra(FILE *f, int ra)
{
    Aluno a;
    long pos = 0;

    rewind(f);
    while (fread(&a, sizeof(Aluno), 1, f) == 1) {
        if (a.ativo && a.ra == ra)
            return pos;
        pos++;
    }
    return -1;
}

int cadastrar_aluno(const char *arquivo, const Aluno *a)
{
    FILE *f;
    Aluno novo;

    if (a->ra <= 0 || !notas_validas(a->notas))
        return -2;

    /* "a+b" abre pra ler e escrever no final, e cria o arquivo se não existir */
    f = fopen(arquivo, "a+b");
    if (f == NULL)
        return -2;

    if (posicao_do_ra(f, a->ra) != -1) {
        fclose(f);
        return -1;    /* RA já cadastrado */
    }

    novo = *a;        /* copia a struct inteira */
    novo.ativo = 1;
    /* entre uma leitura e uma escrita no mesmo FILE precisa de um fseek */
    fseek(f, 0, SEEK_END);
    fwrite(&novo, sizeof(Aluno), 1, f);   /* no modo "a" sempre grava no fim */
    fclose(f);
    return 0;
}

int buscar_aluno(const char *arquivo, int ra, Aluno *saida)
{
    FILE *f = fopen(arquivo, "rb");
    long pos;

    if (f == NULL)
        return -1;

    pos = posicao_do_ra(f, ra);
    if (pos == -1) {
        fclose(f);
        return -1;
    }

    /* pula direto pro registro: posição * tamanho de cada struct */
    fseek(f, pos * (long)sizeof(Aluno), SEEK_SET);
    fread(saida, sizeof(Aluno), 1, f);
    fclose(f);
    return 0;
}

/* lê o registro, muda e grava por cima no mesmo lugar */
static int regravar(const char *arquivo, int ra, const float *notas, int remover)
{
    FILE *f = fopen(arquivo, "r+b");   /* r+ = ler e escrever sem apagar o que tem */
    Aluno a;
    long pos;
    int i;

    if (f == NULL)
        return -1;

    pos = posicao_do_ra(f, ra);
    if (pos == -1) {
        fclose(f);
        return -1;
    }

    fseek(f, pos * (long)sizeof(Aluno), SEEK_SET);
    fread(&a, sizeof(Aluno), 1, f);

    if (remover)
        a.ativo = 0;
    else
        for (i = 0; i < NUM_NOTAS; i++)
            a.notas[i] = notas[i];

    /* depois do fread o cursor andou, então volta pro começo do registro */
    fseek(f, pos * (long)sizeof(Aluno), SEEK_SET);
    fwrite(&a, sizeof(Aluno), 1, f);
    fclose(f);
    return 0;
}

int atualizar_notas(const char *arquivo, int ra, const float notas[])
{
    if (!notas_validas(notas))
        return -2;
    return regravar(arquivo, ra, notas, 0);
}

int remover_aluno(const char *arquivo, int ra)
{
    return regravar(arquivo, ra, NULL, 1);
}

Aluno *carregar_alunos(const char *arquivo, int *qtd)
{
    FILE *f = fopen(arquivo, "rb");
    Aluno *vetor, a;
    long total;
    int n = 0;

    *qtd = 0;
    if (f == NULL)
        return NULL;

    /* descobre quantos registros tem olhando o tamanho do arquivo */
    fseek(f, 0, SEEK_END);
    total = ftell(f) / (long)sizeof(Aluno);
    rewind(f);

    if (total == 0) {
        fclose(f);
        return NULL;
    }

    vetor = malloc(total * sizeof(Aluno));
    if (vetor == NULL) {
        fclose(f);
        return NULL;
    }

    while (fread(&a, sizeof(Aluno), 1, f) == 1)
        if (a.ativo)
            vetor[n++] = a;

    fclose(f);
    *qtd = n;
    return vetor;
}

/* insertion sort, da maior média pra menor */
void ordenar_por_media(Aluno *v, int n)
{
    int i, j;
    Aluno atual;

    for (i = 1; i < n; i++) {
        atual = v[i];
        j = i - 1;
        while (j >= 0 && calcular_media(&v[j]) < calcular_media(&atual)) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = atual;
    }
}

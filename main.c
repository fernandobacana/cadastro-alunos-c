#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"

#define ARQUIVO "alunos.dat"

/* joga fora o que sobrou na linha (o \n que o scanf deixa pra trás) */
static void limpar_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

static int ler_int(const char *msg)
{
    int x;
    printf("%s", msg);
    while (scanf("%d", &x) != 1) {
        limpar_buffer();
        printf("  Digite um número inteiro: ");
    }
    limpar_buffer();
    return x;
}

static float ler_float(const char *msg)
{
    float x;
    printf("%s", msg);
    while (scanf("%f", &x) != 1) {
        limpar_buffer();
        printf("  Digite um número (use ponto, ex: 7.5): ");
    }
    limpar_buffer();
    return x;
}

/* fgets lê com espaço (scanf %s para no primeiro espaço) */
static void ler_texto(const char *msg, char *destino, int tamanho)
{
    printf("%s", msg);
    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }
    destino[strcspn(destino, "\n")] = '\0';   /* tira o \n do final */
}

static void ler_notas(float notas[])
{
    int i;
    char msg[30];
    for (i = 0; i < NUM_NOTAS; i++) {
        sprintf(msg, "Nota %d: ", i + 1);
        notas[i] = ler_float(msg);
    }
}

static void mostrar(const Aluno *a)
{
    printf("%-8d %-28.28s %-18.18s %5.1f  %s\n",
           a->ra, a->nome, a->curso, calcular_media(a), situacao(a));
}

static void opcao_cadastrar(void)
{
    Aluno a;
    int r;

    a.ra = ler_int("\nRA: ");
    ler_texto("Nome: ", a.nome, TAM_NOME);
    ler_texto("Curso: ", a.curso, TAM_CURSO);
    ler_notas(a.notas);

    r = cadastrar_aluno(ARQUIVO, &a);
    if (r == 0)
        printf("Aluno cadastrado! Média: %.1f\n", calcular_media(&a));
    else if (r == -1)
        printf("Já existe aluno com o RA %d\n", a.ra);
    else
        printf("Não deu pra cadastrar (RA tem que ser positivo e notas de 0 a 10)\n");
}

static void opcao_buscar(void)
{
    Aluno a;
    int i;
    int ra = ler_int("\nRA para buscar: ");

    if (buscar_aluno(ARQUIVO, ra, &a) != 0) {
        printf("Aluno não encontrado\n");
        return;
    }
    printf("\nRA: %d\nNome: %s\nCurso: %s\nNotas:", a.ra, a.nome, a.curso);
    for (i = 0; i < NUM_NOTAS; i++)
        printf(" %.1f", a.notas[i]);
    printf("\nMédia: %.1f (%s)\n", calcular_media(&a), situacao(&a));
}

static void opcao_listar(void)
{
    int n, i;
    Aluno *v = carregar_alunos(ARQUIVO, &n);

    if (n == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        free(v);
        return;
    }
    printf("\n%-8s %-28s %-18s %5s  %s\n", "RA", "NOME", "CURSO", "MÉDIA", "SITUAÇÃO");
    for (i = 0; i < n; i++)
        mostrar(&v[i]);
    free(v);
}

static void opcao_atualizar(void)
{
    float notas[NUM_NOTAS];
    int ra = ler_int("\nRA do aluno: ");
    int r;

    ler_notas(notas);
    r = atualizar_notas(ARQUIVO, ra, notas);
    if (r == 0)
        printf("Notas atualizadas!\n");
    else if (r == -1)
        printf("Aluno não encontrado\n");
    else
        printf("Notas têm que ser de 0 a 10\n");
}

static void opcao_remover(void)
{
    int ra = ler_int("\nRA do aluno: ");
    if (remover_aluno(ARQUIVO, ra) == 0)
        printf("Aluno removido.\n");
    else
        printf("Aluno não encontrado\n");
}

static void opcao_relatorio(void)
{
    int n, i, aprovados = 0;
    float soma = 0;
    Aluno *v = carregar_alunos(ARQUIVO, &n);

    if (n == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        free(v);
        return;
    }

    ordenar_por_media(v, n);
    printf("\n===== RANKING POR MÉDIA =====\n");
    for (i = 0; i < n; i++) {
        printf("%2dº ", i + 1);
        mostrar(&v[i]);
        soma += calcular_media(&v[i]);
        if (calcular_media(&v[i]) >= MEDIA_APROVACAO)
            aprovados++;
    }
    printf("\nMédia da turma: %.2f\n", soma / n);
    printf("Aprovados: %d de %d (%.0f%%)\n", aprovados, n, 100.0 * aprovados / n);

    free(v);   /* devolve a memória do malloc */
}

int main(void)
{
    int op;

    do {
        printf("\n===== CADASTRO DE ALUNOS =====\n");
        printf("1 - Cadastrar\n2 - Buscar por RA\n3 - Listar\n");
        printf("4 - Atualizar notas\n5 - Remover\n6 - Relatório\n0 - Sair\n");
        op = ler_int("Opção: ");

        switch (op) {
            case 1: opcao_cadastrar(); break;
            case 2: opcao_buscar(); break;
            case 3: opcao_listar(); break;
            case 4: opcao_atualizar(); break;
            case 5: opcao_remover(); break;
            case 6: opcao_relatorio(); break;
            case 0: printf("Até mais!\n"); break;
            default: printf("Opção inválida\n");
        }
    } while (op != 0);

    return 0;
}

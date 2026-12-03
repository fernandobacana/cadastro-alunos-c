/* Testes das funções de aluno.c
   compilar e rodar: make testes   (ou veja o README) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include "aluno.h"

#define ARQ_TESTE "teste_alunos.dat"

static int quase_igual(float a, float b)
{
    return fabsf(a - b) < 0.001f;
}

static Aluno criar(int ra, const char *nome, float n1, float n2, float n3)
{
    Aluno a;
    memset(&a, 0, sizeof(Aluno));
    a.ra = ra;
    strcpy(a.nome, nome);
    strcpy(a.curso, "CDIA");
    a.notas[0] = n1;
    a.notas[1] = n2;
    a.notas[2] = n3;
    return a;
}

static void teste_media_e_situacao(void)
{
    Aluno a = criar(1, "Teste", 6, 7, 8);
    Aluno b = criar(2, "Teste", 2, 4, 3);

    assert(quase_igual(calcular_media(&a), 7.0f));
    assert(strcmp(situacao(&a), "Aprovado") == 0);
    assert(strcmp(situacao(&b), "Reprovado") == 0);
    printf("ok: média e situação\n");
}

static void teste_cadastro_e_busca(void)
{
    Aluno a = criar(100, "Ana Souza", 8, 9, 10), lido;

    assert(cadastrar_aluno(ARQ_TESTE, &a) == 0);
    assert(cadastrar_aluno(ARQ_TESTE, &a) == -1);     /* RA repetido */
    assert(buscar_aluno(ARQ_TESTE, 100, &lido) == 0);
    assert(strcmp(lido.nome, "Ana Souza") == 0);
    assert(buscar_aluno(ARQ_TESTE, 999, &lido) == -1);
    printf("ok: cadastro e busca\n");
}

static void teste_validacao(void)
{
    Aluno nota_errada = criar(200, "X", 11, 5, 5);
    Aluno ra_errado = criar(-5, "Y", 5, 5, 5);

    assert(cadastrar_aluno(ARQ_TESTE, &nota_errada) == -2);
    assert(cadastrar_aluno(ARQ_TESTE, &ra_errado) == -2);
    printf("ok: validação de nota e RA\n");
}

static void teste_atualizar(void)
{
    Aluno b = criar(101, "Bruno Lima", 3, 3, 3), lido;
    float novas[NUM_NOTAS] = {7, 8, 9};
    float invalidas[NUM_NOTAS] = {7, -1, 9};

    assert(cadastrar_aluno(ARQ_TESTE, &b) == 0);
    assert(atualizar_notas(ARQ_TESTE, 101, novas) == 0);
    assert(atualizar_notas(ARQ_TESTE, 101, invalidas) == -2);
    assert(atualizar_notas(ARQ_TESTE, 555, novas) == -1);

    buscar_aluno(ARQ_TESTE, 101, &lido);
    assert(quase_igual(calcular_media(&lido), 8.0f));

    /* o outro aluno não pode ter sido mexido */
    buscar_aluno(ARQ_TESTE, 100, &lido);
    assert(quase_igual(calcular_media(&lido), 9.0f));
    printf("ok: atualizar notas no lugar certo do arquivo\n");
}

static void teste_remover_e_carregar(void)
{
    Aluno c = criar(102, "Carla Mendes", 5, 5, 5), lido;
    Aluno *v;
    int n;

    cadastrar_aluno(ARQ_TESTE, &c);
    assert(remover_aluno(ARQ_TESTE, 101) == 0);
    assert(buscar_aluno(ARQ_TESTE, 101, &lido) == -1);
    assert(remover_aluno(ARQ_TESTE, 101) == -1);

    /* depois de removido, o RA pode ser usado de novo */
    c.ra = 101;
    assert(cadastrar_aluno(ARQ_TESTE, &c) == 0);

    v = carregar_alunos(ARQ_TESTE, &n);
    assert(n == 3);                 /* 100, 102 e o novo 101 */
    free(v);
    printf("ok: remoção lógica e carregar\n");
}

static void teste_ordenacao(void)
{
    Aluno v[4];
    v[0] = criar(1, "A", 5, 5, 5);
    v[1] = criar(2, "B", 9, 9, 9);
    v[2] = criar(3, "C", 1, 1, 1);
    v[3] = criar(4, "D", 7, 7, 7);

    ordenar_por_media(v, 4);
    assert(v[0].ra == 2 && v[1].ra == 4 && v[2].ra == 1 && v[3].ra == 3);
    printf("ok: ordenação por média\n");
}

int main(void)
{
    remove(ARQ_TESTE);   /* começa do zero */

    teste_media_e_situacao();
    teste_cadastro_e_busca();
    teste_validacao();
    teste_atualizar();
    teste_remover_e_carregar();
    teste_ordenacao();

    remove(ARQ_TESTE);
    printf("\nTodos os testes passaram!\n");
    return 0;
}

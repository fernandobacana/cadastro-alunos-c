#ifndef ALUNO_H
#define ALUNO_H

#define TAM_NOME 60
#define TAM_CURSO 40
#define NUM_NOTAS 3
#define MEDIA_APROVACAO 5.0f

typedef struct {
    int ra;
    char nome[TAM_NOME];
    char curso[TAM_CURSO];
    float notas[NUM_NOTAS];
    int ativo;              /* 1 = cadastrado, 0 = removido (remoção lógica) */
} Aluno;

/* cálculos */
float calcular_media(const Aluno *a);
const char *situacao(const Aluno *a);
int notas_validas(const float notas[]);

/* arquivo binário
   retornos: 0 = deu certo, -1 = não achou / já existe, -2 = erro no arquivo ou dado inválido */
int cadastrar_aluno(const char *arquivo, const Aluno *a);
int buscar_aluno(const char *arquivo, int ra, Aluno *saida);
int atualizar_notas(const char *arquivo, int ra, const float notas[]);
int remover_aluno(const char *arquivo, int ra);

/* carrega todos os alunos ativos num vetor alocado com malloc.
   quem chamar precisa dar free() no vetor depois */
Aluno *carregar_alunos(const char *arquivo, int *qtd);

void ordenar_por_media(Aluno *v, int n);

#endif

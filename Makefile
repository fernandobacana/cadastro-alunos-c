CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic

cadastro: main.c aluno.c aluno.h
	$(CC) $(CFLAGS) -o cadastro main.c aluno.c

testes: testes.c aluno.c aluno.h
	$(CC) $(CFLAGS) -o testes testes.c aluno.c -lm
	./testes

clean:
	rm -f cadastro testes *.dat

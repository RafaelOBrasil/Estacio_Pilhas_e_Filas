#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM 5

typedef struct {
    char nome;
    int id;
} Peca;

typedef struct {
    Peca fila[TAM];
    int front;
    int rear;
    int count;
} Fila;

// -------------------- FUNÇÕES --------------------

void inicializarFila(Fila *f) {
    f->front = 0;
    f->rear = 0;
    f->count = 0;
}

char tipos[] = {'I','O','T','L'};

Peca gerarPeca(int id) {
    Peca p;
    p.nome = tipos[rand() % 4];
    p.id = id;
    return p;
}

int enqueue(Fila *f, Peca p) {
    if (f->count == TAM) {
        return 0; // cheia
    }
    f->fila[f->rear] = p;
    f->rear = (f->rear + 1) % TAM;
    f->count++;
    return 1;
}

int dequeue(Fila *f, Peca *removida) {
    if (f->count == 0) {
        return 0; // vazia
    }
    *removida = f->fila[f->front];
    f->front = (f->front + 1) % TAM;
    f->count--;
    return 1;
}

void exibirFila(Fila *f) {
    printf("\nFila de peças:\n");
    if (f->count == 0) {
        printf("[vazia]\n");
        return;
    }
    int i = f->front;
    for (int c = 0; c < f->count; c++) {
        printf("[%c %d] ", f->fila[i].nome, f->fila[i].id);
        i = (i + 1) % TAM;
    }
    printf("\n");
}

// -------------------- MAIN --------------------

int main() {
    srand(time(NULL));
    Fila f;
    inicializarFila(&f);

    int idGlobal = 0;
    int opcao;

    // Inicializa a fila com 5 peças
    for (int i = 0; i < TAM; i++) {
        enqueue(&f, gerarPeca(idGlobal++));
    }

    do {
        exibirFila(&f);

        printf("\nOpções:\n");
        printf("1 - Jogar peça (dequeue)\n");
        printf("2 - Inserir nova peça (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            Peca removida;
            if (dequeue(&f, &removida)) {
                printf("Peça jogada: [%c %d]\n", removida.nome, removida.id);
            } else {
                printf("Fila vazia!\n");
            }
        } else if (opcao == 2) {
            Peca nova = gerarPeca(idGlobal++);
            if (enqueue(&f, nova)) {
                printf("Peça inserida: [%c %d]\n", nova.nome, nova.id);
            } else {
                printf("Fila cheia!\n");
            }
        }

    } while (opcao != 0);

    return 0;
}

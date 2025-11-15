#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

typedef struct {
    char nome;
    int id;
} Peca;

// ----------- FILA CIRCULAR -----------
typedef struct {
    Peca fila[TAM_FILA];
    int front;
    int rear;
    int count;
} Fila;

// ----------- PILHA -----------
typedef struct {
    Peca pilha[TAM_PILHA];
    int topo;
} Pilha;

char tipos[] = {'I','O','T','L'};

// -------------------- FUNÇÕES --------------------

void inicializarFila(Fila *f) {
    f->front = 0;
    f->rear = 0;
    f->count = 0;
}

void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

Peca gerarPeca(int id) {
    Peca p;
    p.nome = tipos[rand() % 4];
    p.id = id;
    return p;
}

int enqueue(Fila *f, Peca p) {
    if (f->count == TAM_FILA) return 0;
    f->fila[f->rear] = p;
    f->rear = (f->rear + 1) % TAM_FILA;
    f->count++;
    return 1;
}

int dequeue(Fila *f, Peca *removida) {
    if (f->count == 0) return 0;
    *removida = f->fila[f->front];
    f->front = (f->front + 1) % TAM_FILA;
    f->count--;
    return 1;
}

int push(Pilha *p, Peca x) {
    if (p->topo == TAM_PILHA - 1) return 0;
    p->pilha[++p->topo] = x;
    return 1;
}

int pop(Pilha *p, Peca *removida) {
    if (p->topo == -1) return 0;
    *removida = p->pilha[p->topo--];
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
        i = (i + 1) % TAM_FILA;
    }
    printf("\n");
}

void exibirPilha(Pilha *p) {
    printf("\nPilha de reserva (Topo -> Base):\n");
    if (p->topo == -1) {
        printf("[vazia]\n");
        return;
    }
    for (int i = p->topo; i >= 0; i--) {
        printf("[%c %d] ", p->pilha[i].nome, p->pilha[i].id);
    }
    printf("\n");
}

// -------------------- MAIN --------------------

int main() {
    srand(time(NULL));

    Fila fila;
    Pilha reserva;

    inicializarFila(&fila);
    inicializarPilha(&reserva);

    int idGlobal = 0;
    int opcao;

    // Preenche a fila inicial
    for (int i = 0; i < TAM_FILA; i++) {
        enqueue(&fila, gerarPeca(idGlobal++));
    }

    do {
        printf("\n-----------------------------------\n");
        exibirFila(&fila);
        exibirPilha(&reserva);
        printf("-----------------------------------\n");

        printf("Opções:\n");
        printf("1 - Jogar peça\n");
        printf("2 - Reservar peça\n");
        printf("3 - Usar peça reservada\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            Peca removida;
            if (dequeue(&fila, &removida)) {
                printf("Peça jogada: [%c %d]\n", removida.nome, removida.id);
                enqueue(&fila, gerarPeca(idGlobal++));
            } else {
                printf("Fila vazia!\n");
            }
        }
        else if (opcao == 2) {
            Peca removida;
            if (dequeue(&fila, &removida)) {
                if (push(&reserva, removida)) {
                    printf("Peça reservada: [%c %d]\n", removida.nome, removida.id);
                    enqueue(&fila, gerarPeca(idGlobal++));
                } else {
                    printf("Pilha cheia! Não é possível reservar.\n");
                    // devolve a peça pra fila? NÃO! Regras dizem que saiu → acabou.
                }
            } else {
                printf("Fila vazia!\n");
            }
        }
        else if (opcao == 3) {
            Peca removida;
            if (pop(&reserva, &removida)) {
                printf("Peça usada da reserva: [%c %d]\n", removida.nome, removida.id);
                enqueue(&fila, gerarPeca(idGlobal++));
            } else {
                printf("Pilha vazia!\n");
            }
        }

    } while (opcao != 0);

    return 0;
}

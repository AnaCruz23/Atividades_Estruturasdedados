#include <stdio.h>
#include <stdlib.h>

struct No {
  int dado;
  struct No* prox;
};

struct Pilha {
    struct No* topo;
};

void adiciona(struct Pilha* pilha, int dado) {
    struct No* novo = (struct No*) malloc(sizeof(struct No));
    novo->dado = dado;
    novo->prox = NULL;
    if (pilha->topo == NULL) {
        pilha->topo = novo;
    }
    else {
        novo->prox = pilha->topo;
        pilha->topo = novo;
    }
}

void remover(struct Pilha* pilha) {
    if (pilha->topo == NULL) {
        printf("pilha vazia!!!\n");
    }
    else {
        struct No* temp = pilha->topo;
        pilha->topo = temp->prox;
        free(temp);
    }
}

void mostrar(struct Pilha* pilha) {
    struct No* pi;
    for (pi = pilha->topo; pi != NULL; pi = pi->prox) {
        printf("%d ", pi->dado);
    }
}

int main() {
    struct Pilha pilha;
    adiciona(&pilha, 10);
    adiciona(&pilha, 5);
    mostrar(&pilha);
    remover(&pilha);
    mostrar(&pilha);
    remover(&pilha);
    remover(&pilha);
    return 0;
}
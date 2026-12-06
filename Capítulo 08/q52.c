#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_TEXTO 96

/* ===================== PILHA (LIFO) ===================== */

typedef struct {
    int  id;
    char descricao[TAM_TEXTO];
} Acao;

typedef struct NoPilha {
    Acao dado;
    struct NoPilha *prox;
} NoPilha;

typedef struct {
    NoPilha *topo;
} Pilha;

static Acao criar_acao(int id, const char *descricao) {
    Acao a;
    memset(&a, 0, sizeof a);              /* bytes previsiveis ao gravar em arquivo */
    a.id = id;
    snprintf(a.descricao, sizeof a.descricao, "%s", descricao);
    return a;
}

void pilha_inicializar(Pilha *p) {
    p->topo = NULL;
}

/* Retorna 1 em sucesso, 0 se faltar memoria. */
int pilha_push(Pilha *p, Acao a) {
    NoPilha *no = malloc(sizeof *no);
    if (no == NULL) return 0;
    no->dado = a;
    no->prox = p->topo;
    p->topo = no;
    return 1;
}

/* Percorre do topo ate a base sem alterar a pilha. */
void pilha_exibir(const Pilha *p) {
    if (p->topo == NULL) {
        printf("  (pilha vazia)\n");
        return;
    }
    printf("  TOPO\n");
    for (const NoPilha *aux = p->topo; aux != NULL; aux = aux->prox)
        printf("  [%d] %s\n", aux->dado.id, aux->dado.descricao);
    printf("  BASE\n");
}

/* Retorna 1 se removeu, 0 se a pilha estava vazia. 'saida' pode ser NULL. */
int pilha_pop(Pilha *p, Acao *saida) {
    if (p->topo == NULL) return 0;
    NoPilha *rem = p->topo;
    if (saida != NULL) *saida = rem->dado;
    p->topo = rem->prox;
    free(rem);
    return 1;
}

void pilha_liberar(Pilha *p) {
    while (pilha_pop(p, NULL)) { }
}

/* ===================== TESTES ===================== */

static void tenta_pop(Pilha *p) {
    Acao a;
    if (pilha_pop(p, &a)) printf("pop -> removeu [%d] %s\n", a.id, a.descricao);
    else printf("pop -> nada para remover (pilha vazia)\n");
}

int main(void) {
    Pilha pilha;
    pilha_inicializar(&pilha);

    printf("=== Teste 1: pilha vazia ===\n");
    pilha_exibir(&pilha);
    tenta_pop(&pilha);

    printf("\n=== Teste 2: um elemento ===\n");
    pilha_push(&pilha, criar_acao(1, "Abriu chamado"));
    pilha_exibir(&pilha);
    tenta_pop(&pilha);
    pilha_exibir(&pilha);
    tenta_pop(&pilha);

    printf("\n=== Teste 3: varios elementos ===\n");
    pilha_push(&pilha, criar_acao(1, "Abriu chamado"));
    pilha_push(&pilha, criar_acao(2, "Enviou resposta"));
    pilha_push(&pilha, criar_acao(3, "Escalou para nivel 2"));
    pilha_exibir(&pilha);
    tenta_pop(&pilha);
    pilha_exibir(&pilha);

    pilha_liberar(&pilha);
    return 0;
}

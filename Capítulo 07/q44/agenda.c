#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "agenda.h"

/* ---------- Q42: representacao interna (escondida do main) ---------- */
typedef struct No {
    Missao dado;
    struct No *prox;
} No;

struct Agenda {
    No *inicio;
};

/* ---------- funcoes auxiliares internas ---------- */
static int missao_valida(const Missao *m) {
    return m->id > 0 && m->titulo[0] != '\0' &&
           m->prioridade >= 1 && m->prioridade <= 5;
}

/* devolve NULL se a missao for invalida ou faltar memoria */
static No *novo_no(Missao m) {
    if (!missao_valida(&m)) return NULL;
    No *n = malloc(sizeof(No));
    if (n == NULL) return NULL;
    n->dado = m;
    n->prox = NULL;
    return n;
}

/* Q44: busca o primeiro no com o id informado (NULL se nao existir) */
static No *buscar(const Agenda *a, int id) {
    No *p = a->inicio;
    while (p != NULL && p->dado.id != id)
        p = p->prox;
    return p;
}


/* ---------- Q41 ---------- */
Missao missao_criar(int id, const char *titulo, int prioridade) {
    Missao m;
    m.id = id;
    strncpy(m.titulo, titulo, sizeof(m.titulo) - 1);
    m.titulo[sizeof(m.titulo) - 1] = '\0';
    m.prioridade = prioridade;
    return m;
}

void missao_exibir(const Missao *m) {
    printf("[id %d] %s (prioridade %d)\n", m->id, m->titulo, m->prioridade);
}


/* ---------- Q42 ---------- */
Agenda *agenda_criar(void) {
    Agenda *a = malloc(sizeof(Agenda));
    if (a != NULL) a->inicio = NULL;
    return a;
}

int agenda_inserir_inicio(Agenda *a, Missao m) {
    No *n = novo_no(m);
    if (n == NULL) return -1;
    n->prox = a->inicio;
    a->inicio = n;
    return 1;
}


/* ---------- Q43 ---------- */
void agenda_exibir(const Agenda *a) {
    if (a->inicio == NULL) {
        printf("Agenda vazia.\n");
        return;
    }
    for (No *p = a->inicio; p != NULL; p = p->prox)
        missao_exibir(&p->dado);
}

int agenda_inserir_fim(Agenda *a, Missao m) {
    No *n = novo_no(m);
    if (n == NULL) return -1;
    if (a->inicio == NULL) {
        a->inicio = n;
    } else {
        No *p = a->inicio;
        while (p->prox != NULL) p = p->prox;
        p->prox = n;
    }
    return 1;
}


/* ---------- Q44 ---------- */
int agenda_inserir_depois(Agenda *a, int id_ref, Missao m) {
    No *ref = buscar(a, id_ref);
    if (ref == NULL) return 0;
    No *n = novo_no(m);
    if (n == NULL) return -1;
    n->prox = ref->prox;
    ref->prox = n;
    return 1;
}


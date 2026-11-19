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


/* ---------- Q45 ---------- */
int agenda_inserir_antes(Agenda *a, int id_ref, Missao m) {
    No *ant = NULL, *atual = a->inicio;
    while (atual != NULL && atual->dado.id != id_ref) {
        ant = atual;
        atual = atual->prox;
    }
    if (atual == NULL) return 0;
    No *n = novo_no(m);
    if (n == NULL) return -1;
    n->prox = atual;
    if (ant == NULL) a->inicio = n;   /* inserir antes do primeiro */
    else ant->prox = n;
    return 1;
}

int agenda_remover_inicio(Agenda *a, Missao *out) {
    if (a->inicio == NULL) return 0;
    No *r = a->inicio;
    *out = r->dado;          /* guarda os dados antes de liberar */
    a->inicio = r->prox;     /* atualiza o inicio antes do free */
    free(r);
    return 1;
}


/* ---------- Q46 ---------- */
int agenda_remover_fim(Agenda *a, Missao *out) {
    if (a->inicio == NULL) return 0;
    No *ant = NULL, *p = a->inicio;
    while (p->prox != NULL) {
        ant = p;
        p = p->prox;
    }
    *out = p->dado;
    if (ant == NULL) a->inicio = NULL;   /* era o unico elemento */
    else ant->prox = NULL;
    free(p);
    return 1;
}

int agenda_remover_id(Agenda *a, int id, Missao *out) {
    No *ant = NULL, *atual = a->inicio;
    while (atual != NULL && atual->dado.id != id) {
        ant = atual;
        atual = atual->prox;
    }
    if (atual == NULL) return 0;
    *out = atual->dado;
    if (ant == NULL) a->inicio = atual->prox;
    else ant->prox = atual->prox;
    free(atual);
    return 1;
}


/* ---------- Q47 ---------- */
int agenda_remover_depois(Agenda *a, int id_ref, Missao *out) {
    No *ref = buscar(a, id_ref);
    if (ref == NULL || ref->prox == NULL) return 0;  /* sem ref ou ref e o ultimo */
    No *r = ref->prox;
    *out = r->dado;
    ref->prox = r->prox;
    free(r);
    return 1;
}

int agenda_remover_antes(Agenda *a, int id_ref, Missao *out) {
    No *ant2 = NULL, *ant = NULL, *atual = a->inicio;
    while (atual != NULL && atual->dado.id != id_ref) {
        ant2 = ant;
        ant = atual;
        atual = atual->prox;
    }
    if (atual == NULL || ant == NULL) return 0;  /* sem ref ou ref e o primeiro */
    *out = ant->dado;
    if (ant2 == NULL) a->inicio = atual;   /* removido era o primeiro */
    else ant2->prox = atual;
    free(ant);
    return 1;
}


/* ---------- Q48 ---------- */
void agenda_limpar(Agenda *a) {
    No *p = a->inicio;
    while (p != NULL) {
        No *prox = p->prox;   /* salva o proximo antes do free */
        free(p);
        p = prox;
    }
    a->inicio = NULL;
}

void agenda_destruir(Agenda *a) {
    if (a == NULL) return;
    agenda_limpar(a);
    free(a);
}

int agenda_alterar(Agenda *a, int id, Missao novos_dados) {
    No *ref = buscar(a, id);
    if (ref == NULL) return 0;
    novos_dados.id = id;                 /* a chave nao muda */
    if (!missao_valida(&novos_dados)) return -1;
    ref->dado = novos_dados;
    return 1;
}


/* ---------- Q49 ---------- */
int agenda_contar(const Agenda *a) {
    int c = 0;
    for (No *p = a->inicio; p != NULL; p = p->prox) c++;
    return c;
}

/* Insere no fim para manter a ordem do vetor. */
int agenda_importar_lote(Agenda *a, const Missao *v, int n) {
    if (v == NULL || n <= 0) return 0;
    for (int i = 0; i < n; i++)
        if (agenda_inserir_fim(a, v[i]) != 1) return -1;
    return 1;
}


/* ---------- Q50 ---------- */
/* Decisao: ordenacao por TROCA DE DADOS (bubble sort) - mais simples que
 * religar ponteiros e nao altera o encadeamento dos nos. */
static int vem_depois(const Missao *x, const Missao *y) {
    if (x->prioridade != y->prioridade) return x->prioridade < y->prioridade;
    return x->id > y->id;
}

void agenda_ordenar(Agenda *a) {
    int trocou;
    do {
        trocou = 0;
        for (No *p = a->inicio; p != NULL && p->prox != NULL; p = p->prox) {
            if (vem_depois(&p->dado, &p->prox->dado)) {
                Missao tmp = p->dado;
                p->dado = p->prox->dado;
                p->prox->dado = tmp;
                trocou = 1;
            }
        }
    } while (trocou);
}

int agenda_salvar(const Agenda *a, const char *arquivo) {
    FILE *f = fopen(arquivo, "wb");
    if (f == NULL) return -1;
    for (No *p = a->inicio; p != NULL; p = p->prox) {
        if (fwrite(&p->dado, sizeof(Missao), 1, f) != 1) {
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    return 1;
}


/* ---------- Q51 ---------- */
int agenda_carregar(Agenda *a, const char *arquivo) {
    if (a->inicio != NULL) return 0;       /* recusa: evita duplicar */
    FILE *f = fopen(arquivo, "rb");
    if (f == NULL) return 1;               /* sem arquivo: continua vazia */
    Missao m;
    while (fread(&m, sizeof(Missao), 1, f) == 1) {
        if (!missao_valida(&m) || agenda_inserir_fim(a, m) != 1) {
            fclose(f);
            agenda_limpar(a);              /* nao deixa carga pela metade */
            return -1;
        }
    }
    fclose(f);
    return 1;
}

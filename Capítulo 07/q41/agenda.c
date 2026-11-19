#include <stdio.h>
#include <string.h>
#include "agenda.h"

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


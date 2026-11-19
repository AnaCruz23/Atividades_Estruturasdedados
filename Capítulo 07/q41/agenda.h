#ifndef AGENDA_H
#define AGENDA_H

/* ---------- Q41: tipo Missao ---------- */
typedef struct {
    int id;              /* chave unica da missao */
    char titulo[50];
    int prioridade;      /* 1 (baixa) a 5 (alta) */
} Missao;

Missao missao_criar(int id, const char *titulo, int prioridade);
void   missao_exibir(const Missao *m);

#endif

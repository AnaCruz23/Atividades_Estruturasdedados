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

/* ---------- Q42: tipo opaco (nos ficam escondidos no .c) ---------- */
typedef struct Agenda Agenda;

/*
 * Convencao de retorno das operacoes:
 *   1  = sucesso
 *   0  = nao encontrado / operacao impossivel (lista nao muda)
 *  -1  = erro (falha de alocacao, dado invalido ou de arquivo)
 */

/* Q42: cria a lista vazia e insere no inicio */
Agenda *agenda_criar(void);
int agenda_inserir_inicio(Agenda *a, Missao m);

/* Q43: exibe a lista e insere no fim */
void agenda_exibir(const Agenda *a);
int  agenda_inserir_fim(Agenda *a, Missao m);

/* Q44: insere logo depois da missao com id_ref */
int agenda_inserir_depois(Agenda *a, int id_ref, Missao m);

/* Q45: insere antes de id_ref; remove o primeiro (dados em *out) */
int agenda_inserir_antes(Agenda *a, int id_ref, Missao m);
int agenda_remover_inicio(Agenda *a, Missao *out);

/* Q46: remove o ultimo; remove a primeira missao com o id informado */
int agenda_remover_fim(Agenda *a, Missao *out);
int agenda_remover_id(Agenda *a, int id, Missao *out);

/* Q47: remove a missao imediatamente anterior / posterior a id_ref */
int agenda_remover_antes(Agenda *a, int id_ref, Missao *out);
int agenda_remover_depois(Agenda *a, int id_ref, Missao *out);

/* Q48: esvazia e destroi a lista; altera missao (o id original e preservado).
 * alterar retorna -1 se os novos dados forem invalidos. */
void agenda_limpar(Agenda *a);
void agenda_destruir(Agenda *a);
int  agenda_alterar(Agenda *a, int id, Missao novos_dados);

/* Q49: conta; importa lote no FIM (a ordem do vetor e preservada) */
int agenda_contar(const Agenda *a);
int agenda_importar_lote(Agenda *a, const Missao *v, int n);

/* Q50: ordena por prioridade (maior primeiro; empate: menor id primeiro)
 * e salva so os dados (sem ponteiros) em arquivo binario. */
void agenda_ordenar(Agenda *a);
int  agenda_salvar(const Agenda *a, const char *arquivo);

/* Q51: carrega do arquivo, na ordem gravada.
 * Se a lista NAO estiver vazia, o carregamento e recusado (retorna 0),
 * evitando duplicacao. Arquivo inexistente = lista continua vazia (1). */
int agenda_carregar(Agenda *a, const char *arquivo);

#endif

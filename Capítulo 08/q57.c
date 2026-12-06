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

int pilha_esta_vazia(const Pilha *p) {
    return p->topo == NULL;
}

/* Retorna 1 e copia o topo em 'saida'; retorna 0 se vazia (saida intacta). */
int pilha_peek(const Pilha *p, Acao *saida) {
    if (saida == NULL || pilha_esta_vazia(p)) return 0;
    *saida = p->topo->dado;
    return 1;
}

size_t pilha_tamanho(const Pilha *p) {
    size_t n = 0;
    for (const NoPilha *aux = p->topo; aux != NULL; aux = aux->prox) n++;
    return n;
}

int pilha_push(Pilha *p, Acao a) {
    NoPilha *no = malloc(sizeof *no);
    if (no == NULL) return 0;
    no->dado = a;
    no->prox = p->topo;
    p->topo = no;
    return 1;
}

void pilha_exibir(const Pilha *p) {
    if (pilha_esta_vazia(p)) {
        printf("  (pilha vazia)\n");
        return;
    }
    printf("  TOPO\n");
    for (const NoPilha *aux = p->topo; aux != NULL; aux = aux->prox)
        printf("  [%d] %s\n", aux->dado.id, aux->dado.descricao);
    printf("  BASE\n");
}

int pilha_pop(Pilha *p, Acao *saida) {
    if (pilha_esta_vazia(p)) return 0;
    NoPilha *rem = p->topo;
    if (saida != NULL) *saida = rem->dado;
    p->topo = rem->prox;
    free(rem);
    return 1;
}

void pilha_liberar(Pilha *p) {
    while (pilha_pop(p, NULL)) { }
}

/* Inversao por reencadeamento: nenhum no e criado, perdido ou duplicado. */
void pilha_inverter(Pilha *p) {
    NoPilha *anterior = NULL, *atual = p->topo;
    while (atual != NULL) {
        NoPilha *prox = atual->prox;
        atual->prox = anterior;
        anterior = atual;
        atual = prox;
    }
    p->topo = anterior;
}

/* Grava SOMENTE os dados, do topo a base. Retorna 1 ok, 0 erro. */
int pilha_salvar(const Pilha *p, const char *arquivo) {
    FILE *f = fopen(arquivo, "wb");
    if (f == NULL) return 0;
    for (const NoPilha *aux = p->topo; aux != NULL; aux = aux->prox) {
        if (fwrite(&aux->dado, sizeof(Acao), 1, f) != 1) {
            fclose(f);
            return 0;
        }
    }
    return fclose(f) == 0;
}

/*
 * O arquivo guarda topo -> base. Dar push a cada leitura inverte a ordem
 * (o 1o lido, que era o topo, acabaria na base). Correcao: apos carregar,
 * inverte-se a pilha reconstruida.
 * Retorno: 1 = carregado, 0 = arquivo ausente/nao abriu (pilha inalterada),
 *         -1 = erro de leitura (pilha inalterada).
 */
int pilha_carregar(Pilha *p, const char *arquivo) {
    FILE *f = fopen(arquivo, "rb");
    if (f == NULL) return 0;   /* nao abriu: trata como arquivo inexistente */

    Pilha tmp;
    pilha_inicializar(&tmp);
    Acao a;
    int ok = 1;
    while (fread(&a, sizeof a, 1, f) == 1) {   /* para na ultima leitura completa */
        if (!pilha_push(&tmp, a)) { ok = 0; break; }
    }
    if (ferror(f)) ok = 0;
    fclose(f);

    if (!ok) {
        pilha_liberar(&tmp);
        return -1;
    }
    pilha_inverter(&tmp);                      /* restaura a ordem original */
    pilha_liberar(p);                          /* evita duplicar dados atuais */
    *p = tmp;
    return 1;
}

int pilha_proximo_id(const Pilha *p) {
    int maior = 0;
    for (const NoPilha *aux = p->topo; aux != NULL; aux = aux->prox)
        if (aux->dado.id > maior) maior = aux->dado.id;
    return maior + 1;
}

/* ===================== FILA (FIFO) ===================== */

#define TAM_NOME 50

typedef struct {
    int  id;
    char nome[TAM_NOME];
} Jogador;

typedef struct NoFila {
    Jogador dado;
    struct NoFila *prox;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
} Fila;

static Jogador criar_jogador(int id, const char *nome) {
    Jogador j;
    memset(&j, 0, sizeof j);
    j.id = id;
    snprintf(j.nome, sizeof j.nome, "%s", nome);
    return j;
}

void fila_inicializar(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

/* Insere sempre no fim. Retorna 1 ok, 0 sem memoria. */
int fila_enqueue(Fila *f, Jogador j) {
    NoFila *no = malloc(sizeof *no);
    if (no == NULL) return 0;
    no->dado = j;
    no->prox = NULL;
    if (f->fim == NULL) {          /* fila vazia: no e inicio e fim */
        f->inicio = no;
        f->fim = no;
    } else {                       /* 1 ou mais elementos */
        f->fim->prox = no;
        f->fim = no;
    }
    return 1;
}

void fila_exibir(const Fila *f) {
    if (f->inicio == NULL) {
        printf("  (fila vazia)\n");
        return;
    }
    printf("  INICIO\n");
    for (const NoFila *aux = f->inicio; aux != NULL; aux = aux->prox)
        printf("  [%d] %s\n", aux->dado.id, aux->dado.nome);
    printf("  FIM\n");
}

/* Remove o primeiro. Retorna 1 se removeu, 0 se vazia. 'saida' pode ser NULL. */
int fila_dequeue(Fila *f, Jogador *saida) {
    if (f->inicio == NULL) return 0;
    NoFila *rem = f->inicio;
    if (saida != NULL) *saida = rem->dado;
    f->inicio = rem->prox;
    if (f->inicio == NULL)         /* removeu o ultimo: fim tambem vira NULL */
        f->fim = NULL;
    free(rem);
    return 1;
}

void fila_liberar(Fila *f) {
    while (fila_dequeue(f, NULL)) { }
}

int fila_proximo_id(const Fila *f) {
    int maior = 0;
    for (const NoFila *aux = f->inicio; aux != NULL; aux = aux->prox)
        if (aux->dado.id > maior) maior = aux->dado.id;
    return maior + 1;
}

int fila_esta_vazia(const Fila *f) {
    return f->inicio == NULL;
}

/* Copia o primeiro jogador sem alterar inicio/fim. 0 se vazia. */
int fila_front(const Fila *f, Jogador *saida) {
    if (saida == NULL || fila_esta_vazia(f)) return 0;
    *saida = f->inicio->dado;
    return 1;
}

/* Grava so os dados, do inicio ao fim. Retorna 1 ok, 0 erro. */
int fila_salvar(const Fila *f, const char *arquivo) {
    FILE *fp = fopen(arquivo, "wb");
    if (fp == NULL) return 0;
    for (const NoFila *aux = f->inicio; aux != NULL; aux = aux->prox) {
        if (fwrite(&aux->dado, sizeof(Jogador), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }
    }
    return fclose(fp) == 0;
}

/*
 * Cada registro volta por fila_enqueue (insere no fim), preservando a ordem.
 * Monta uma fila temporaria e so substitui a atual se tudo der certo, entao
 * carregar duas vezes nunca duplica jogadores.
 * Retorno: 1 = carregado, 0 = arquivo ausente/nao abriu (fila inalterada), -1 = erro.
 */
int fila_carregar(Fila *f, const char *arquivo) {
    FILE *fp = fopen(arquivo, "rb");
    if (fp == NULL) return 0;  /* nao abriu: trata como arquivo inexistente */

    Fila tmp;
    fila_inicializar(&tmp);
    Jogador j;
    int ok = 1;
    while (fread(&j, sizeof j, 1, fp) == 1) {
        if (!fila_enqueue(&tmp, j)) { ok = 0; break; }
    }
    if (ferror(fp)) ok = 0;
    fclose(fp);

    if (!ok) {
        fila_liberar(&tmp);
        return -1;
    }
    fila_liberar(f);
    *f = tmp;
    return 1;
}

/* ===================== ENTRADA / MENU ===================== */

static int ler_linha(const char *prompt, char *buf, size_t n) {
    printf("%s", prompt);
    if (fgets(buf, (int)n, stdin) == NULL) return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* 0 = EOF (tratado como sair), -1 = entrada invalida. */
static int ler_opcao(void) {
    char buf[32], *fim;
    if (!ler_linha("Opcao: ", buf, sizeof buf)) return 0;
    long v = strtol(buf, &fim, 10);
    if (fim == buf || *fim != '\0') return -1;
    return (int)v;
}

static void acao_registrar(Pilha *p, int *proximo_id) {
    char desc[TAM_TEXTO];
    if (!ler_linha("Descricao da acao: ", desc, sizeof desc) || desc[0] == '\0') {
        printf("Descricao invalida.\n");
        return;
    }
    if (pilha_push(p, criar_acao(*proximo_id, desc))) {
        printf("Acao #%d registrada.\n", *proximo_id);
        (*proximo_id)++;
    } else {
        printf("Erro: sem memoria.\n");
    }
}

static void acao_consultar_topo(const Pilha *p) {
    Acao a;
    size_t antes = pilha_tamanho(p);
    if (pilha_peek(p, &a))
        printf("Proxima a desfazer: [%d] %s\n", a.id, a.descricao);
    else
        printf("Nao ha acao para desfazer.\n");
    printf("Tamanho antes do peek: %zu | depois: %zu\n", antes, pilha_tamanho(p));
}

static void acao_desfazer(Pilha *p) {
    Acao a;
    if (pilha_esta_vazia(p)) {
        printf("Nao ha acao para desfazer.\n");
        return;
    }
    pilha_pop(p, &a);
    printf("Acao desfeita: [%d] %s\n", a.id, a.descricao);
}

#define ARQ_PILHA "historico.bin"

static void salvar_pilha(const Pilha *p) {
    if (pilha_salvar(p, ARQ_PILHA)) printf("Historico salvo em %s.\n", ARQ_PILHA);
    else printf("Erro ao salvar %s.\n", ARQ_PILHA);
}

static void carregar_pilha(Pilha *p, int *proximo_id) {
    int r = pilha_carregar(p, ARQ_PILHA);
    if (r < 0) {
        printf("Erro ao ler %s; historico mantido.\n", ARQ_PILHA);
    } else if (r == 0) {
        printf("%s nao existe ou nao pode ser aberto; historico mantido.\n", ARQ_PILHA);
    } else {
        *proximo_id = pilha_proximo_id(p);
        printf("Historico carregado.\n");
    }
}

static void acao_cadastrar_jogador(Fila *f, int *proximo_id) {
    char nome[TAM_NOME];
    if (!ler_linha("Nome do jogador: ", nome, sizeof nome) || nome[0] == '\0') {
        printf("Nome invalido.\n");
        return;
    }
    if (fila_enqueue(f, criar_jogador(*proximo_id, nome))) {
        printf("Jogador #%d entrou na fila.\n", *proximo_id);
        (*proximo_id)++;
    } else {
        printf("Erro: sem memoria.\n");
    }
}

static int confirmar(const char *pergunta) {
    char r[8];
    if (!ler_linha(pergunta, r, sizeof r)) return 0;
    return r[0] == 's' || r[0] == 'S';
}

static void acao_consultar_proximo(const Fila *f) {
    Jogador j;
    if (fila_front(f, &j)) printf("Proximo da fila: [%d] %s\n", j.id, j.nome);
    else printf("Fila vazia.\n");
}

/* Mostra o proximo, so remove (dequeue) apos confirmar e registra na pilha. */
static void acao_atender(Fila *f, Pilha *p, int *proximo_id_acao) {
    Jogador j;
    if (!fila_front(f, &j)) {
        printf("Fila vazia: ninguem para atender.\n");
        return;
    }
    printf("Proximo: [%d] %s\n", j.id, j.nome);
    if (!confirmar("Confirmar atendimento? (s/n): ")) {
        printf("Cancelado. O jogador continua na fila.\n");
        return;
    }
    char desc[TAM_TEXTO];
    snprintf(desc, sizeof desc, "Atendido: %s (jogador #%d)", j.nome, j.id);
    /* empilha antes de remover: se faltar memoria, o jogador nao se perde */
    if (!pilha_push(p, criar_acao(*proximo_id_acao, desc))) {
        printf("Erro: sem memoria; atendimento nao registrado.\n");
        return;
    }
    (*proximo_id_acao)++;
    fila_dequeue(f, NULL);

    printf("Atendimento concluido.\nFila agora:\n");
    fila_exibir(f);
    printf("Novo topo da pilha:\n");
    Acao topo;
    if (pilha_peek(p, &topo)) printf("  [%d] %s\n", topo.id, topo.descricao);
}

#define ARQ_FILA "fila.bin"

static void salvar_fila(const Fila *f) {
    if (fila_salvar(f, ARQ_FILA)) printf("Fila salva em %s.\n", ARQ_FILA);
    else printf("Erro ao salvar %s.\n", ARQ_FILA);
}

static void carregar_fila(Fila *f, int *proximo_id) {
    int r = fila_carregar(f, ARQ_FILA);
    if (r < 0) {
        printf("Erro ao ler %s; fila mantida.\n", ARQ_FILA);
    } else if (r == 0) {
        printf("%s nao existe ou nao pode ser aberto; fila mantida.\n", ARQ_FILA);
    } else {
        *proximo_id = fila_proximo_id(f);
        printf("Fila carregada.\n");
    }
}

static void menu(void) {
    printf("\n--- CENTRAL DE SUPORTE ---\n"
           "1)  Cadastrar jogador na fila\n"
           "2)  Consultar proximo jogador\n"
           "3)  Atender proximo jogador\n"
           "4)  Exibir fila\n"
           "5)  Auditar historico (topo -> base)\n"
           "6)  Consultar ultima acao\n"
           "7)  Desfazer ultima acao do historico\n"
           "8)  Historico em ordem cronologica\n"
           "9)  Salvar fila e historico\n"
           "10) Carregar fila e historico\n"
           "11) Registrar acao manual no historico\n"
           "0)  Sair\n");
}

int main(void) {
    Pilha pilha;
    Fila fila;
    pilha_inicializar(&pilha);
    fila_inicializar(&fila);
    int id_acao = 1, id_jogador = 1, op;

    /* arquivos ausentes: segue normalmente com estruturas vazias */
    carregar_pilha(&pilha, &id_acao);
    carregar_fila(&fila, &id_jogador);

    do {
        menu();
        op = ler_opcao();
        switch (op) {
            case 1:  acao_cadastrar_jogador(&fila, &id_jogador); break;
            case 2:  acao_consultar_proximo(&fila);              break;
            case 3:  acao_atender(&fila, &pilha, &id_acao);      break;
            case 4:  fila_exibir(&fila);                         break;
            case 5:  pilha_exibir(&pilha);                       break;
            case 6:  acao_consultar_topo(&pilha);                break;
            case 7:  acao_desfazer(&pilha);                      break;
            case 8:  pilha_inverter(&pilha);
                     pilha_exibir(&pilha);
                     pilha_inverter(&pilha);                     break;
            case 9:  salvar_pilha(&pilha); salvar_fila(&fila);   break;
            case 10: carregar_pilha(&pilha, &id_acao);
                     carregar_fila(&fila, &id_jogador);          break;
            case 11: acao_registrar(&pilha, &id_acao);           break;
            case 0:  break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 0);

    if (confirmar("Salvar fila e historico antes de sair? (s/n): ")) {
        salvar_pilha(&pilha);
        salvar_fila(&fila);
    }
    pilha_liberar(&pilha);   /* libera todos os nos restantes */
    fila_liberar(&fila);
    return 0;
}

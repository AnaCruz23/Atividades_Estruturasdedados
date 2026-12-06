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

static void menu(void) {
    printf("\n--- HISTORICO DE ACOES ---\n"
           "1) Registrar acao\n"
           "2) Consultar proxima acao a desfazer\n"
           "3) Desfazer ultima acao\n"
           "4) Exibir historico\n"
           "5) Inverter historico (ordem cronologica)\n"
           "6) Salvar em arquivo\n"
           "7) Carregar do arquivo\n"
           "0) Sair (salva automaticamente)\n");
}

int main(void) {
    Pilha pilha;
    pilha_inicializar(&pilha);
    int proximo_id = 1, op;

    carregar_pilha(&pilha, &proximo_id);   /* sem arquivo: segue com pilha vazia */

    do {
        menu();
        op = ler_opcao();
        switch (op) {
            case 1: acao_registrar(&pilha, &proximo_id); break;
            case 2: acao_consultar_topo(&pilha);         break;
            case 3: acao_desfazer(&pilha);               break;
            case 4: pilha_exibir(&pilha);                break;
            case 5: pilha_inverter(&pilha); pilha_exibir(&pilha); break;
            case 6: salvar_pilha(&pilha);                break;
            case 7: carregar_pilha(&pilha, &proximo_id); break;
            case 0: break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 0);

    salvar_pilha(&pilha);
    pilha_liberar(&pilha);
    return 0;
}

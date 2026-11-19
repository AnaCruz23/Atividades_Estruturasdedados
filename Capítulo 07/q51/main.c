#include <stdio.h>
#include "agenda.h"

#define MAX_LOTE 10
#define ARQUIVO "agenda.bin"

static Missao ler_missao(void) {
    int id, prio;
    char titulo[50];
    printf("ID: ");
    scanf("%d", &id);
    printf("Titulo: ");
    scanf(" %49[^\n]", titulo);
    printf("Prioridade (1-5): ");
    scanf("%d", &prio);
    return missao_criar(id, titulo, prio);
}

static void mostrar_resultado(int r) {
    if (r == 1) printf("Operacao realizada.\n");
    else if (r == 0) printf("Nao foi possivel (referencia ausente / lista vazia / recusado).\n");
    else printf("Erro (dados invalidos, arquivo ou memoria).\n");
}

/* mostra a missao removida, se houve remocao */
static void resultado_remocao(int r, const Missao *m) {
    if (r == 1) {
        printf("Removida: ");
        missao_exibir(m);
    } else {
        mostrar_resultado(r);
    }
}

static void menu(void) {
    printf("\n--- AGENDA DE MISSOES ---\n"
           " 1 - Inserir no inicio\n"
           " 2 - Inserir no fim\n"
           " 3 - Exibir agenda\n"
           " 4 - Inserir depois de um id\n"
           " 5 - Inserir antes de um id\n"
           " 6 - Remover primeira\n"
           " 7 - Remover ultima\n"
           " 8 - Remover por id\n"
           " 9 - Remover antes de um id\n"
           "10 - Remover depois de um id\n"
           "11 - Alterar missao\n"
           "12 - Limpar agenda\n"
           "13 - Contar missoes\n"
           "14 - Importar lote\n"
           "15 - Ordenar por prioridade\n"
           "16 - Salvar em arquivo\n"
           "17 - Carregar do arquivo\n"
           " 0 - Sair\n"
           "Opcao: ");
}

int main(void) {
    Agenda *ag = agenda_criar();
    if (ag == NULL) {
        printf("Sem memoria.\n");
        return 1;
    }

    int op;
    Missao m;
    int id;
    int r;
    Missao removida;

    do {
        menu();
        if (scanf("%d", &op) != 1) break;

        switch (op) {
        case 1:
            m = ler_missao();
            mostrar_resultado(agenda_inserir_inicio(ag, m));
            break;
        case 2:
            m = ler_missao();
            mostrar_resultado(agenda_inserir_fim(ag, m));
            break;
        case 3:
            agenda_exibir(ag);
            break;
        case 4:
            printf("ID de referencia: ");
            scanf("%d", &id);
            m = ler_missao();
            mostrar_resultado(agenda_inserir_depois(ag, id, m));
            break;
        case 5:
            printf("ID de referencia: ");
            scanf("%d", &id);
            m = ler_missao();
            mostrar_resultado(agenda_inserir_antes(ag, id, m));
            break;
        case 6:
            r = agenda_remover_inicio(ag, &removida);
            resultado_remocao(r, &removida);
            break;
        case 7:
            r = agenda_remover_fim(ag, &removida);
            resultado_remocao(r, &removida);
            break;
        case 8:
            printf("ID a remover: ");
            scanf("%d", &id);
            r = agenda_remover_id(ag, id, &removida);
            resultado_remocao(r, &removida);
            break;
        case 9:
            printf("ID de referencia: ");
            scanf("%d", &id);
            r = agenda_remover_antes(ag, id, &removida);
            resultado_remocao(r, &removida);
            break;
        case 10:
            printf("ID de referencia: ");
            scanf("%d", &id);
            r = agenda_remover_depois(ag, id, &removida);
            resultado_remocao(r, &removida);
            break;
        case 11:
            printf("ID da missao a alterar: ");
            scanf("%d", &id);
            printf("Novos dados (o ID digitado sera ignorado):\n");
            m = ler_missao();
            mostrar_resultado(agenda_alterar(ag, id, m));
            break;
        case 12:
            agenda_limpar(ag);
            printf("Agenda limpa.\n");
            break;
        case 13:
            printf("Total: %d\n", agenda_contar(ag));
            break;
        case 14:
            {
                Missao lote[MAX_LOTE];
                int n;
                printf("Quantas missoes no lote (1-%d)? ", MAX_LOTE);
                scanf("%d", &n);
                if (n < 1 || n > MAX_LOTE) {
                    printf("Quantidade invalida.\n");
                    break;
                }
                for (int i = 0; i < n; i++) {
                    printf("Missao %d:\n", i + 1);
                    lote[i] = ler_missao();
                }
                printf("Tamanho antes: %d\n", agenda_contar(ag));
                mostrar_resultado(agenda_importar_lote(ag, lote, n));
                printf("Tamanho depois: %d\n", agenda_contar(ag));
            }
            break;
        case 15:
            agenda_ordenar(ag);
            printf("Agenda ordenada.\n");
            break;
        case 16:
            mostrar_resultado(agenda_salvar(ag, ARQUIVO));
            break;
        case 17:
            mostrar_resultado(agenda_carregar(ag, ARQUIVO));
            break;
        case 0:
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (op != 0);

    agenda_destruir(ag);   /* Q48: limpeza automatica ao encerrar */
    return 0;
}

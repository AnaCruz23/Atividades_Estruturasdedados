#include <stdio.h>
#include "agenda.h"

int main(void) {
    Missao a = missao_criar(1, "Resgatar a nave", 5);
    Missao b = missao_criar(2, "Coletar combustivel", 3);

    missao_exibir(&a);
    missao_exibir(&b);
    return 0;
}

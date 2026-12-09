#include "abb.h"
#include "trie.h"
#include "busca.h"
#include <string.h>
#include <ctype.h>
#include <time.h>


void percorrerAND(NoABB* menor, NoABB* maior, int* cont) {
    if (menor == NULL)
        return;

    percorrerAND(menor->esq, maior, cont);

    NoABB* outro = buscarDocumento(maior, menor->nomeDoc);
    if (outro != NULL) {
        printf("  %s -> soma das frequencias: %d (%d + %d)\n",menor->nomeDoc, menor->frequencia + outro->frequencia, menor->frequencia, outro->frequencia);
        (*cont)++;
    }

    percorrerAND(menor->dir, maior, cont);
}


void buscarAND(NoABB* abb1, NoABB* abb2) {
    if (abb1 == NULL || abb2 == NULL) {
        printf("Nenhum documento contem os dois termos.\n");
        return;
    }

    int cont = 0;

    // percorre a arvore com MENOS nos
    if (contarNos(abb1) <= contarNos(abb2))
        percorrerAND(abb1, abb2, &cont);
    else
        percorrerAND(abb2, abb1, &cont);

    if (cont == 0)
        printf("Nenhum documento contem os dois termos.\n");
    else
        printf("Total: %d documento(s).\n", cont);
}


/*void benchmarkBuscaLinear(...)
{

}*/

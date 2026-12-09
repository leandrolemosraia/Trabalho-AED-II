#include "abb.h"
#include "trie.h"
#include "busca.h"
#include <string.h>
#include <ctype.h>
#include <time.h>

char **textos = NULL;
int totalTextos = 0;


void percorrerAND(NoABB* menor, NoABB* maior, int* cont, int exibir) {
    if (menor == NULL)
        return;

    percorrerAND(menor->esq, maior, cont, exibir);

    NoABB* outro = buscarDocumento(maior, menor->nomeDoc);
    if (outro != NULL) {
        if(exibir == 1)
            printf("  %s -> soma das frequencias: %d (%d + %d)\n",menor->nomeDoc, menor->frequencia + outro->frequencia, menor->frequencia, outro->frequencia);

        (*cont)++;
    }

    percorrerAND(menor->dir, maior, cont, exibir);
}


void buscarAND(NoABB* abb1, NoABB* abb2) {
    if (abb1 == NULL || abb2 == NULL) {
        printf("Nenhum documento contem os dois termos.\n");
        return;
    }
    int cont = 0;
    //========================||
    int chave = 0;//          ||AO MODIFICAR A CHAVE PARA 1 LIBERA O BENCHMARK DO COMBINAR
    //========================||
    clock_t inicio = clock();



    if(chave == 1){
        for (int repeticao = 0; repeticao < 100000; repeticao++) {
        cont = 0;

        if (contarNos(abb1) <= contarNos(abb2))
            percorrerAND(abb1, abb2, &cont, 0);
        else
            percorrerAND(abb2, abb1, &cont, 0);

        }
        clock_t fim = clock();
        double ms = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;

        if (cont == 0)
            printf("Nenhum documento contem os dois termos.\n");
        else {
            printf("\n\nInicio: %ld\n", (long)inicio);
            printf("Fim: %ld\n", (long)fim);
            printf("Diferenca: %ld\n", (long)(fim - inicio));
            printf("CLOCKS_PER_SEC: %ld\n", (long)CLOCKS_PER_SEC);
            printf("\nTotal: %d documento(s) | tempo: %.3f ms\n", cont, ms / 1000);
        }
    }
    if(chave == 0)
    {
        cont = 0;

        if (contarNos(abb1) <= contarNos(abb2))
            percorrerAND(abb1, abb2, &cont, 1);
        else
            percorrerAND(abb2, abb1, &cont, 1);


    if (cont == 0)
        printf("Nenhum documento contem os dois termos.\n");
    else
        printf("\nTotal: %d documento(s)", cont);
    }
}

void carregarDocBruto(const char *caminho) {
    FILE *f = fopen(caminho, "rb");
    if (f == NULL)
        return;

    fseek(f, 0, SEEK_END);
    long tam = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *buf = malloc(tam + 1);
    if (buf == NULL)
    {
        fclose(f);
        return;
    }

    size_t lidos = fread(buf, 1, tam, f);
    buf[lidos] = '\0';
    fclose(f);

    paraMinusculo(buf);

    char **novo = realloc(textos, (totalTextos + 1) * sizeof(char *));
    if (novo == NULL) { free(buf); return; }

    textos = novo;
    textos[totalTextos] = buf;
    totalTextos++;
}

void benchmarkBuscaLinear(const char *p1, const char *p2) {
    int encontrados = 0;
    clock_t inicio = clock();

    for (int repeticao = 0; repeticao < 1000; repeticao++) {
        for (int i = 0; i < totalTextos; i++) {
            if (strstr(textos[i], p1) != NULL && strstr(textos[i], p2) != NULL)
                encontrados++;
        }
    }

    clock_t fim = clock();
    double ms = (double)(fim - inicio) * 1000.0 / CLOCKS_PER_SEC;
    if(encontrados == 0)
        printf("Nenhum documento contem os dois termos");
    else
    {
        printf("Inicio: %ld\n", (long)inicio);
        printf("Fim: %ld\n", (long)fim);
        printf("Diferenca: %ld\n", (long)(fim - inicio));
        printf("CLOCKS_PER_SEC: %ld\n", (long)CLOCKS_PER_SEC);
        printf("[Linear] %d documento(s) | tempo: %.3f ms\n", encontrados / 1000, ms / 1000);
    }
    for (int i = 0; i < totalTextos; i++)
        free(textos[i]);

    free(textos);
}

#include "abb.h"
#include "trie.h"
#include <string.h>
#include <ctype.h>



NoABB* criarNoABB(NoABB* raiz, const char* nomeDoc) {
    NoABB* novo = (NoABB*) malloc(sizeof(NoABB));
    if (novo != NULL) {
        strcpy(novo->nomeDoc, nomeDoc);
        novo->frequencia = 1;
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
}


NoABB* inserirDocumento(NoABB* raiz, const char* nomeDoc) {
    if (raiz == NULL) {
        return criarNoABB(raiz, nomeDoc);
    }

    int cmp = strcmp(nomeDoc, raiz->nomeDoc);

    if (cmp < 0) {
        raiz->esq = inserirDocumento(raiz->esq, nomeDoc);
    } else if (cmp > 0) {
        raiz->dir = inserirDocumento(raiz->dir, nomeDoc);
    } else {
        raiz->frequencia++;
    }

    return raiz;
}
NoABB* buscarDocumento(NoABB* raiz, const char* nomeDoc)
{
if (raiz == NULL)
    {
        return NULL;
    }

    int cmp = strcmp(nomeDoc, raiz->nomeDoc);

    // Encontrou o documento exato
    if (cmp == 0)
     {
        return raiz;
    }

    // Se vier antes em ordem alfabética, busca na esquerda
    if (cmp < 0)
    {
        return buscarDocumento(raiz->esq, nomeDoc);
    }

    // Se vier depois, busca na direita
    return buscarDocumento(raiz->dir, nomeDoc);
}

void exibirFrasesDoArquivo(const char* caminhoPasta, const char* nomeDoc, const char* palavra, int* contador) {
    char caminhoCompleto[512];
    snprintf(caminhoCompleto, sizeof(caminhoCompleto), "%s/%s", caminhoPasta, nomeDoc);

    FILE* arquivo = fopen(caminhoCompleto, "r");
    if (arquivo == NULL) {
        return;
    }

    char linha[1024];
    char linhaMinuscula[1024];


    while (fgets(linha, sizeof(linha), arquivo) != NULL && *contador < 10) {

        strcpy(linhaMinuscula, linha);
        paraMinusculo(linhaMinuscula);


        if (strstr(linhaMinuscula, palavra) != NULL) {
            printf("\n[Arquivo: %s]\n>> %s", nomeDoc, linha);
            (*contador)++;
        }
    }

    fclose(arquivo);
}

// Percorre a ABB e chama a leitura das frases até atingir 10 resultados
void imprimirABB(NoABB* raiz, const char* caminhoPasta, const char* palavra, int* contador) {
    if (raiz == NULL || *contador >= 10) {
        return;
    }

    imprimirABB(raiz->esq, caminhoPasta, palavra, contador);

    if (*contador < 10) {
        exibirFrasesDoArquivo(caminhoPasta, raiz->nomeDoc, palavra, contador);
    }

    imprimirABB(raiz->dir, caminhoPasta, palavra, contador);
}

int alturaABB(NoABB* raiz) {
    if (raiz == NULL) {
        return -1;
    }

    int alturaEsq = alturaABB(raiz->esq);
    int alturaDir = alturaABB(raiz->dir);

    if (alturaEsq > alturaDir) {
        return alturaEsq + 1;
    }
    else
        return alturaDir + 1;

}

int contarNos(NoABB* raiz) {
    if (raiz == NULL) {
        return 0;
    }

    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}

void liberarNoABB(NoABB* raiz) {
    if (raiz == NULL)
        return;


    liberarNoABB(raiz->esq);
    liberarNoABB(raiz->dir);
    free(raiz);
}

void estatisticas (NoABB* raiz)
{
    if(raiz == NULL)
        return;

    printf("Liberando ABB -> nos: %d | altura: %d\n", contarNos(raiz), alturaABB(raiz));
    liberarNoABB(raiz);
}



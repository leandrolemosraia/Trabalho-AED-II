#include<stdio.h>
#include<stdlib.h>
#include <dirent.h>

typedef struct NoABB {
    char nomeDoc[100];
    int frequencia;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

NoABB* criarNoABB(NoABB* raiz, const char* nomeDoc);
NoABB* inserirDocumento(NoABB* raiz, const char* nomeDoc);
NoABB* buscarDocumento(NoABB* raiz, const char* nomeDoc);
void imprimirDocumentos(NoABB* raiz);
int alturaABB(NoABB* raiz);
int contarNos(NoABB* raiz);
void imprimirABB(NoABB* raiz, const char* caminhoPasta, const char* palavra, int* contador);
void liberarNoABB(NoABB* raiz);

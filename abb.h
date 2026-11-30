#include<stdio.h>
#include<stdlib.h>
#include <dirent.h>



NoABB* inserirDocumento(NoABB* raiz, int doc_id);
NoABB* buscarDocumento(NoABB* raiz, int doc_id);
void imprimirDocumentos(NoABB* raiz);
int alturaABB(NoABB* raiz);
int contarNos(NoABB* raiz);

#include<stdio.h>
#include<stdlib.h>
#include <dirent.h>
#include "abb.h"
#include "trie.h"

#ifndef BUSCA_H
#define BUSCA_H

void percorrerAND(NoABB* menor, NoABB* maior, int* cont, int exibir);
void buscarAND(NoABB* abb1, NoABB* abb2);
void carregarDocBruto(const char *caminho);
void benchmarkBuscaLinear(const char *p1, const char *p2);


#endif

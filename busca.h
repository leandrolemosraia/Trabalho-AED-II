#include<stdio.h>
#include<stdlib.h>
#include <dirent.h>
#include "abb.h"
#include "trie.h"

#ifndef BUSCA_H
#define BUSCA_H

void percorrerAND(NoABB* menor, NoABB* maior, int* cont);
void buscarAND(NoABB* abb1, NoABB* abb2);
//void benchmarkBuscaLinear(...);


#endif

#include<stdio.h>
#include<stdlib.h>
#include <dirent.h> //biblioteca para ler a pasta toda dos documentos facilitado
#include "abb.h"

#ifndef TRIE_H
#define TRIE_H

typedef struct NoTrie {
    struct NoTrie *filhos[26];
    int ehFimDePalavra;
    struct NoABB *docs;
} NoTrie;


NoTrie* criarNoTrie();
void inserirPalavra(NoTrie* raiz, const char* palavra);
NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo);
void liberarMemoria(NoTrie *no);
void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador);
void carregarPasta(NoTrie *raiz, const char *caminhoPasta);
void processarArquivo(NoTrie *raiz, const char *caminhoArquivo);
void paraMinusculo(char *str);
void registrarPalavraNoDocumento(NoTrie* raiz, const char* palavra, const char* nomeDoc);
void indexarArquivoDocumento(NoTrie *raiz, const char *caminhoArquivo, const char *nomeArquivo);
void carregarPastaDocumentos(NoTrie *raiz, const char *caminhoPastaDocs);
void listarPrimeiros10Docs(NoABB *raizABB, int *contador);
void buscarCarrosPorPalavraChave(NoTrie *raiz, const char *palavraChave);
void raiox(NoTrie* raiz, const char* palavra);


#endif

#include "trie.h"
#include "abb.h"
#include <string.h>
#include <ctype.h>

int palavrasInseridas = 0;

NoTrie* criarNoTrie() {
    NoTrie *no = (NoTrie *)malloc(sizeof(NoTrie));
    if (no == NULL)
        return NULL;

    no->ehFimDePalavra = 0;
    no->docs = NULL;
    for (int i = 0; i < 26; i++) {
        no->filhos[i] = NULL;
    }
    return no;
}

void inserirPalavra(NoTrie* raiz, const char* palavra) {
    if (raiz == NULL || palavra == NULL) return;
    NoTrie *atual = raiz;
    for (size_t i = 0; palavra[i] != '\0'; i++) {
        int indice = palavra[i] - 'a'; //97
        if (indice < 0 || indice >= 26)  //No caso da palavra ser um caracter especial (ex:',ç-") ele ira pular e ignorar
            continue;

        if (atual->filhos[indice] == NULL) {
            atual->filhos[indice] = criarNoTrie();
        }
        atual = atual->filhos[indice];
    }
    if (atual != raiz) {
        palavrasInseridas++;
        atual->ehFimDePalavra = 1;
    }
}


NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo) {
    if (raiz == NULL) return NULL;

    NoTrie *atual = raiz;
    for (size_t i = 0; prefixo[i] != '\0'; i++) {
        int indice = prefixo[i] - 'a';
        if (indice < 0 || indice >= 26 || atual->filhos[indice] == NULL) {
            return NULL;
        }
        atual = atual->filhos[indice];
    }
    return atual;
}

void liberarMemoria(NoTrie *no) {
    if (no == NULL) {
        return;
    }
    for (int i = 0; i < 26; i++) {
        liberarMemoria(no->filhos[i]);
    }
    if (no->docs != NULL)
    {
        liberarNoABB(no->docs);
        no->docs = NULL;
    }
    free(no);
}

void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador) {
    if (noPrefixo == NULL || (contador != NULL && *contador >= 10)) {
        return;
    }

    if (noPrefixo->ehFimDePalavra) {
        buffer[nivel] = '\0';
        printf(">> %s\n", buffer);
        if (contador != NULL)
            (*contador)++;
    }

    for (int i = 0; i < 26; i++) {
        if (noPrefixo->filhos[i] != NULL) {
            buffer[nivel] = 'a' + i;
            sugerirAutocomplete(noPrefixo->filhos[i], buffer, nivel + 1, contador);
        }
    }
}

void paraMinusculo(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void processarArquivo(NoTrie *raiz, const char *caminhoArquivo) {
    FILE *arquivo = fopen(caminhoArquivo, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo: %s\n", caminhoArquivo);
        return;
    }

    char linha[1024];
    const char *delimitadores = " \t\n\r,.;:!?\"'()[]{}";

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char *palavra = strtok(linha, delimitadores);
        while (palavra != NULL) {
            paraMinusculo(palavra);

            if (strlen(palavra) > 1) {
                inserirPalavra(raiz, palavra);
            }

            palavra = strtok(NULL, delimitadores);
        }
    }

    fclose(arquivo);
}

void carregarPasta(NoTrie *raiz, const char *caminhoPasta) {
    DIR *dir = opendir(caminhoPasta);
    if (dir == NULL) {
        printf("Nao foi possivel abrir a pasta: %s\n", caminhoPasta);
        return;
    }

    struct dirent *entrada;
    char caminhoCompleto[512];

    while ((entrada = readdir(dir)) != NULL) {
        if (strcmp(entrada->d_name, ".") == 0 || strcmp(entrada->d_name, "..") == 0) {
            continue;
        }

        if (strstr(entrada->d_name, ".csv") != NULL || strstr(entrada->d_name, ".txt") != NULL) {
            snprintf(caminhoCompleto, sizeof(caminhoCompleto), "%s/%s", caminhoPasta, entrada->d_name);
            processarArquivo(raiz, caminhoCompleto);
        }

    }

    closedir(dir);
}
void registrarPalavraNoDocumento(NoTrie* raiz, const char* palavra, const char* nomeDoc) {
    NoTrie* noPalavra = buscarPrefixo(raiz, palavra);

    // So insere na ABB se a palavra existir na Trie e for fim de palavra
    if (noPalavra != NULL && noPalavra->ehFimDePalavra == 1) {
        noPalavra->docs = inserirDocumento(noPalavra->docs, nomeDoc);
    }
}
void indexarArquivoDocumento(NoTrie *raiz, const char *caminhoArquivo, const char *nomeArquivo) {
    FILE *arquivo = fopen(caminhoArquivo, "r");
    if (arquivo == NULL) return;

    char linha[1024];
    const char *delimitadores = " \t\n\r,.;:!?\"'()[]{}";

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char *palavra = strtok(linha, delimitadores);
        while (palavra != NULL) {
            paraMinusculo(palavra);
            if (strlen(palavra) > 1) {
                registrarPalavraNoDocumento(raiz, palavra, nomeArquivo);
            }
            palavra = strtok(NULL, delimitadores);
        }
    }
    fclose(arquivo);
}

void carregarPastaDocumentos(NoTrie *raiz, const char *caminhoPastaDocs) {
    DIR *dir = opendir(caminhoPastaDocs);
    if (dir == NULL) {
        printf("Nao foi possivel abrir a pasta de documentos: %s\n", caminhoPastaDocs);
        return;
    }

    struct dirent *entrada;
    char caminhoCompleto[512];

    while ((entrada = readdir(dir)) != NULL) {
        if (strcmp(entrada->d_name, ".") == 0 || strcmp(entrada->d_name, "..") == 0) {
            continue;
        }

        if (strstr(entrada->d_name, ".csv") != NULL || strstr(entrada->d_name, ".txt") != NULL) {
            snprintf(caminhoCompleto, sizeof(caminhoCompleto), "%s/%s", caminhoPastaDocs, entrada->d_name);

            // Passa entrada->d_name (o nome do arquivo) direto para a ABB
            indexarArquivoDocumento(raiz, caminhoCompleto, entrada->d_name);
        }
    }

    closedir(dir);
}

// Função auxiliar para percorrer a ABB (em ordem) e imprimir até 10 carros
void listarPrimeiros10Docs(NoABB *raizABB, int *contador) {
    if (raizABB == NULL || *contador >= 10) {
        return;
    }

    listarPrimeiros10Docs(raizABB->esq, contador);

    if (*contador < 10) {
        // Assumindo que o campo na sua struct NoABB se chama 'nomeDoc'
        printf("%d. Carro/Arquivo: %s (Frequencia: %d)\n", (*contador) + 1, raizABB->nomeDoc, raizABB->frequencia);
        (*contador)++;
    }

    listarPrimeiros10Docs(raizABB->dir, contador);
}

// Função principal de pesquisa
void buscarCarrosPorPalavraChave(NoTrie *raiz, const char *palavraChave) {
    char termo[100];
    strcpy(termo, palavraChave);
    paraMinusculo(termo);

    NoTrie *resultado = buscarPrefixo(raiz, termo);

    if (resultado != NULL && resultado->ehFimDePalavra == 1 && resultado->docs != NULL) {
        printf("\n=== Top 10 opnioes relacionados a '%s' ===\n", termo);
        int contador = 0;
        listarPrimeiros10Docs(resultado->docs, &contador);
    } else {
        printf("\nNenhum carro encontrado para a palavra-chave '%s'.\n", termo);
    }
}

void raiox(NoTrie* raiz, const char* palavra) {
    NoTrie* no = buscarPrefixo(raiz, palavra);

    if (no == NULL || no->ehFimDePalavra != 1) {
        printf("Palavra '%s' nao encontrada.\n", palavra);
        return;
    }

    printf("Palavra: %s | documentos (N): %d | altura da ABB: %d\n", palavra, contarNos(no->docs), alturaABB(no->docs));
    printf("\nTOTAL DE PALAVRAS CHAVES INSERIDAS: %d", palavrasInseridas);
}

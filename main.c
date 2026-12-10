#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"
#include "abb.h"
#include "busca.h"


int main() {
    NoTrie *raiz = criarNoTrie();
    int contadorMenu = 0;

    const char *caminhoDocs = "./DocPalavras";
    carregarPasta(raiz, "./PalavrasChaves");
    carregarPastaDocumentos(raiz, caminhoDocs);
    char prefixo[100];
    printf("\n====================================\n");
    printf("\n||       Opnioes de Carros        ||\n");
    printf("\n====================================\n");

    do
    {
        printf("\n\n\n||  DIGITE 'SAIR' ||\n|| 'RaioX' PARA DIAGNOSTICO||\n||  'Combinar' PARA COMBINAR||\n|| 'Bench' PARA BENCHMARK|| '\nDigite o prefixo para pesquisa: ");
        scanf("%s", prefixo);

        paraMinusculo(prefixo);

        if (strcmp(prefixo, "sair") == 0) {
            liberarMemoria(raiz);
            printf("\nSAINDO...\n");
            return 0;
        }

        if (strcmp(prefixo, "raiox") == 0) {
            char palavraRaiox[100];
            printf("Palavra para o raio-x: ");
            scanf("%s", palavraRaiox);
            for (int i = 0; palavraRaiox[i]; i++) {
                palavraRaiox[i] = tolower((unsigned char)palavraRaiox[i]);
            }
            raiox(raiz, palavraRaiox);
            continue;
        }
        if (strcmp(prefixo, "combinar") == 0) {
            char p1[100], p2[100];
            printf("Digite a primeira: ");
            scanf(" %s", p1);
            printf("Digite a segunda: ");
            scanf(" %s", p2);
            paraMinusculo(p1);
            paraMinusculo(p2);

            NoTrie *n1 = buscarPrefixo(raiz, p1);
            NoTrie *n2 = buscarPrefixo(raiz, p2);

            if (n1 == NULL || !n1->ehFimDePalavra || n2 == NULL || !n2->ehFimDePalavra)
                printf("Uma das palavras nao foi encontrada.\n");
            else
                buscarAND(n1->docs, n2->docs);

            continue;
        }

        if (strcmp(prefixo, "bench") == 0) {
            char p1[100], p2[100];
            printf("Digite a primeira: ");
            scanf(" %s", p1);
            printf("Digite a segunda: ");
            scanf(" %s", p2);
            paraMinusculo(p1);
            paraMinusculo(p2);
            benchmarkBuscaLinear(p1, p2);
            continue;
        }

        NoTrie *no = buscarPrefixo(raiz, prefixo);
        if (no != NULL) {
            char buffer[100];
            strcpy(buffer, prefixo);
            int contador = 0;
            sugerirAutocomplete(no, buffer, strlen(prefixo), &contador);

            printf("\nDigite a palavra da lista acima (ou voltar): ");
            scanf("%s", prefixo);

            paraMinusculo(prefixo);

            if (strcmp(prefixo, "voltar") != 0) {
                buscarCarrosPorPalavraChave(raiz, prefixo);

                NoTrie *noPalavra = buscarPrefixo(raiz, prefixo);

                if (noPalavra != NULL && noPalavra->ehFimDePalavra == 1) {
                    printf("\n=== Documentos encontrados (%d) ===\n", contarNos(noPalavra->docs));

                    int contadorFrases = 0;
                    imprimirABB(noPalavra->docs, caminhoDocs, prefixo, &contadorFrases);

                    if (contadorFrases == 0) {
                        printf("Nenhuma frase exibida (verifique se a palavra esta na ABB).\n");
                    }
                    printf("\n");
                }
            }
        }
        else {
            printf("Nenhum termo encontrado.\n");
        }
    } while (contadorMenu != 1);

    return 0;
}

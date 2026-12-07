#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"
#include "abb.h"

int main() {
    NoTrie *raiz = criarNoTrie();
    int contadorMenu = 0;
    
const char *caminhoDocs = "./DocPalavras";
carregarPasta(raiz, "./PalavrasChaves");
carregarPastaDocumentos(raiz, caminhoDocs);
    char prefixo[100];
    int escolha;
    printf("\n====================================\n");
    printf("\n||       Opnioes de Carros        ||\n");
    printf("\n====================================\n");



        printf("VOCE DESEJA PESQUISAR OPNIOES BOAS(1) || RUINS(2) || AMBAS(3)?");
        scanf("%d", &escolha);
        //SOBRE ESSE PRINTF NA SEMANA 3 NOS TEM QUE COLOCAR 2 TIPOS DE PESQUISA DEPOIS DA UMA OLHADA, TO PENSANDO EM COLOCAR  1 2 OU 3 PARA ESSA INFORMACAO
        //AI SO VAI APARECER PALAVRAS CHAVES ESPECIFICAS PARA TAL OCASIAO(AINDA PENSAR SOBRE)SE SURGIR UMA IDEIA MELHOR SO BORA. (NA PASTA BACKUP TEM UM ARQUIVO INFORMATIVO PARA NOS AUXILIAR MOSTRANDO ONDE TA AS BOAS RUINS E MISTAS)

    do
    {
        printf("\n\n\n||DIGITE 1 PARA SAIR||\nDigite o prefixo para pesquisa: ");
        scanf("%99s", prefixo);
        if(strcmp(prefixo, "1") == 0){
            liberarTrie(raiz);
            printf("\nSAINDO...\n");
            return 0;
            }

        for (int i = 0; prefixo[i]; i++) {
            prefixo[i] = tolower((unsigned char)prefixo[i]);
        }

        NoTrie *no = buscarPrefixo(raiz, prefixo);
        if (no != NULL) {
            char buffer[100];
            strcpy(buffer, prefixo);
            int contador = 0;
            sugerirAutocomplete(no, buffer, strlen(prefixo), &contador);

            char palavraEscolhida[100];
            printf("\nDigite a palavra da lista acima (ou 0 para voltar): ");
            scanf("%99s", palavraEscolhida);

                if (strcmp(palavraEscolhida, "0") != 0) {
                buscarCarrosPorPalavraChave(raiz, palavraEscolhida);

                NoTrie *noPalavra = buscarPrefixo(raiz, palavraEscolhida);

                if (noPalavra != NULL && noPalavra->ehFimDePalavra == 1) {
                    printf("\n=== Documentos encontrados (%d) ===\n", contarNos(noPalavra->docs));

                    int contadorFrases = 0;
                    imprimirABB(noPalavra->docs, caminhoDocs, palavraEscolhida, &contadorFrases);

                    if (contadorFrases == 0) {
                        printf("Nenhuma frase exibida (verifique se a palavra esta na ABB).\n");
                    }
                    printf("\n");
                }
            }
        } // <--- Deixe APENAS esta chave fechando o 'if (no != NULL)'
        else {
            printf("Nenhum termo encontrado.\n");
            if (strcmp(prefixo, "1") == 0) {
                liberarTrie(raiz);
                printf("\nSAINDO...\n");
                return 0;
            }
        }
    } while (contadorMenu != 1);

    return 0;
}
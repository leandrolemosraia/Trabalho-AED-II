#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"
#include "abb.h"

int main() {
    NoTrie *raiz = criarNoTrie();
    int contadorMenu = 0;
    //Aqui coloque o destino que vai estar a pasta 'Palavra Chaves'
    carregarPasta(raiz, "f:/users/1645091/Downloads/Trabalho-AED-II-main/Trabalho-AED-II-main/PalavrasChaves");

    char prefixo[100];
    int escolha;
    printf("\n====================================\n");
    printf("\n||       Opnioes de Carros        ||\n");
    printf("\n====================================\n");



        printf("VOCE DESEJA PESQUISAR OPNIOES BOAS || RUINS || AMBAS?");
        scanf("%d", &escolha);
        //SOBRE ESSE PRINTF NA SEMANA 3 NOS TEM QUE COLOCAR 2 TIPOS DE PESQUISA DEPOIS DA UMA OLHADA, TO PENSANDO EM COLOCAR  1 2 OU 3 PARA ESSA INFORMACAO
        //AI SO VAI APARECER PALAVRAS CHAVES ESPECIFICAS PARA TAL OCASIAO(AINDA PENSAR SOBRE)SE SURGIR UMA IDEIA MELHOR SO BORA. (NA PASTA BACKUP TEM UM ARQUIVO INFORMATIVO PARA NOS AUXILIAR MOSTRANDO ONDE TA AS BOAS RUINS E MISTAS)

    do
    {
        printf("\n\n\n||DIGITE 1 PARA SAIR||\nDigite o prefixo para pesquisa: ");
        scanf("%99s", prefixo);

        for (int i = 0; prefixo[i]; i++) {
            prefixo[i] = tolower((unsigned char)prefixo[i]);
        }

        NoTrie *no = buscarPrefixo(raiz, prefixo);
        if (no != NULL) {
            char buffer[100];
            strcpy(buffer, prefixo);
            int contador = 0;
            sugerirAutocomplete(no, buffer, strlen(prefixo), &contador);
        }
        else
        {
            printf("Nenhum termo encontrado.\n");
            if(strcmp(prefixo, "1") == 0){
                liberarTrie(raiz);
                printf("\nSAINDO...\n");
                return 0;
            }
        }
    }while(contadorMenu != 1);
}

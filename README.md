# Trabalho-AED-II✅➖❌
SEMANA 1: Montar a base de dados do grupo (mínimo de 100 arquivos .txt), implementar o leitor e normalizador de texto em C, e construir a Árvore de Prefixos (Trie) para armazenar todo o vocabulário único e suportar o recurso de autocomplete:
(✅)100 Arquivos; (✅)Leitor de arquivos; (✅)Arvore trie; (✅)Autocomplete; (✅)Prefixo funcional no terminal <text>

SEMANA 2:Conectar cada palavra final da Trie à sua própria Árvore Binária de Busca (ABB)(✅), permitindo registrar em quais documentos cada termo aparece(✅), contabilizar sua frequência e diagnosticar a altura real das árvores geradas.(✅)

SEMANA 3:Em qualquer buscador real, raramente pesquisamos por uma única palavra isolada. Quando um usuário digita dois termos na barra de pesquisa — por exemplo, "algoritmo" e "caminho" — ele deseja encontrar apenas os documentos que tratam dos dois assuntos simultaneamente.Percorre a árvore com menor número de nós e, para cada doc_id encontrado, verifica via buscarDocumento se ele também existe na segunda árvore. Caso exista em ambas, exibe o documento e a soma das frequências dos dois termos.❌

executando um benchmark com a mesma consulta AND varrendo os textos brutos carregados em um vetor em memória (sem utilizar Trie ou ABB), cronometrando o tempo gasto com a biblioteca <time.h> (clock()) para comparar com a busca indexada.❌

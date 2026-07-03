#include <stdio.h>
#include <stdlib.h>
#include "biblioteca.h" 

int main(int argc, char *argv[]){
    if (argc < 2) {
        printf("Erro: Arquivo de save nao informado.\n");
        printf("Uso correto: ./programa <nome_do_arquivo.txt>\n");
        return 1; 
    }

    char *nomeArquivo = argv[1];

    struct LivroMagico *biblioteca[100];

    inicializarVetor(biblioteca);
    
    carregarBiblioteca(biblioteca, nomeArquivo);

    int opcao;
    int idBusca;

    do {
        printf("\n========================================\n");
        printf("      BIBLIOTECA MAGICA - INVENTARIO    \n");
        printf("========================================\n");
        printf("1. Cadastrar Livro Magico\n");
        printf("2. Deletar Livro\n"); 
        printf("3. Mostrar detalhes de um Livro\n");
        printf("4. Editar um Livro\n");
        printf("5. Listar todos os titulos\n");
        printf("6. Sair e Salvar\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");
        
        
        if (scanf("%d", &opcao) != 1) {
            while(getchar() != '\n'); 
            opcao = -1;
        }

        switch(opcao) {
            case 1:
                cadastrarLivro(biblioteca);
                break;
            case 2:
                printf("\nDigite o ID do livro a ser deletado: ");
                scanf("%d", &idBusca);
                deletarLivro(biblioteca, idBusca); 
                break;
            case 3:
                printf("\nDigite o ID do livro que deseja visualizar: ");
                scanf("%d", &idBusca);
                mostrarLivro(biblioteca, idBusca);
                break;
            case 4:
                printf("\nDigite o ID do livro que deseja editar: ");
                scanf("%d", &idBusca);
                editarLivro(biblioteca, idBusca);
                break;
            case 5:
                listarTitulos(biblioteca);
                break;
            case 6:
                printf("\nSalvando o inventario e fechando a Biblioteca Magica...\n");
                salvarBiblioteca(biblioteca, nomeArquivo); 
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while (opcao != 6);

    return 0;
}
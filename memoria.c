#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "biblioteca.h"

void inicializarVetor(struct LivroMagico **biblioteca) {
    for (int i = 0; i < 100; i++) {
        biblioteca[i] = NULL;
    }
}

void cadastrarLivro(struct LivroMagico **biblioteca) {
    int i;
   
    for (i = 0; i < 100; i++) {
        if (biblioteca[i] == NULL) {
            
            biblioteca[i] = (struct LivroMagico*) malloc(sizeof(struct LivroMagico));
            
            
            printf("\n--- Cadastrando novo Livro Magico ---\n");
            printf("ID: ");
            scanf("%d", &biblioteca[i]->id);
            getchar(); 

            printf("Titulo: ");
            fgets(biblioteca[i]->titulo, 100, stdin);
            biblioteca[i]->titulo[strcspn(biblioteca[i]->titulo, "\n")] = 0; 

            printf("Nome do Autor: ");
            fgets(biblioteca[i]->autor.nome, 100, stdin);
            biblioteca[i]->autor.nome[strcspn(biblioteca[i]->autor.nome, "\n")] = 0;

            printf("Data de escrita (dia mes ano): ");
            scanf("%d %d %d", &biblioteca[i]->data_escrita.dia, 
                              &biblioteca[i]->data_escrita.mes, 
                              &biblioteca[i]->data_escrita.ano);
            
            printf("Sucesso! Livro cadastrado na posicao %d.\n", i);
            return; 
        }
    }
    printf("\nErro: Biblioteca cheia!\n");
}

void deletarLivro(struct LivroMagico **biblioteca, int id) {
    for (int i = 0; i < 100; i++) {
        if (biblioteca[i] != NULL && biblioteca[i]->id == id) {
            free(biblioteca[i]);
            
            biblioteca[i] = NULL;
            
            printf("\nLivro ID %d removido com sucesso!\n", id);
            return;
        }
    }
    printf("\nErro: Livro com ID %d nao encontrado.\n", id);
}

void mostrarLivro(struct LivroMagico **biblioteca, int id) {
    for (int i = 0; i < 100; i++) {
        if (biblioteca[i] != NULL && biblioteca[i]->id == id) {
            printf("\n--- Detalhes do Livro ---\n");
            printf("ID: %d\n", biblioteca[i]->id);
            printf("Titulo: %s\n", biblioteca[i]->titulo);
            printf("Autor: %s\n", biblioteca[i]->autor.nome);
            printf("Data de Escrita: %02d/%02d/%d\n", 
                   biblioteca[i]->data_escrita.dia, 
                   biblioteca[i]->data_escrita.mes, 
                   biblioteca[i]->data_escrita.ano);
            return;
        }
    }
    printf("\nErro: Livro com ID %d nao encontrado.\n", id);
}
void editarLivro(struct LivroMagico **biblioteca, int id) {
    for (int i = 0; i < 100; i++) {
        if (biblioteca[i] != NULL && biblioteca[i]->id == id) {
            printf("\n--- Editando Livro ID: %d ---\n", id);
            
            getchar();

            printf("Titulo atual: %s\n", biblioteca[i]->titulo);
            printf("Novo Titulo (ou pressione enter para manter): ");
            
            char buffer[100];
            fgets(buffer, 100, stdin);
            if (buffer[0] != '\n') {
                buffer[strcspn(buffer, "\n")] = 0;
                strcpy(biblioteca[i]->titulo, buffer);
            }

            printf("Nova Data de escrita (dia mes ano): ");
            scanf("%d %d %d", &biblioteca[i]->data_escrita.dia, 
                              &biblioteca[i]->data_escrita.mes, 
                              &biblioteca[i]->data_escrita.ano);
            getchar(); 

            printf("Livro editado com sucesso!\n");
            return;
        }
    }
    printf("\nErro: Livro com ID %d nao encontrado.\n", id);
}

void listarTitulos(struct LivroMagico **biblioteca) {
    printf("\n--- Inventario da Biblioteca ---\n");
    int encontrou = 0;
    for (int i = 0; i < 100; i++) {
        if (biblioteca[i] != NULL) {
            printf("ID: %d | Titulo: %s\n", biblioteca[i]->id, biblioteca[i]->titulo);
            encontrou = 1;
        }
    }
    if (!encontrou) {
        printf("A biblioteca esta vazia.\n");
    }
}

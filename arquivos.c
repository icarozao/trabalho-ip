#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "biblioteca.h"

void descriptografar(char* str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] != '\n') { 
            str[i] = (char)(255 - (unsigned char)str[i]);
        }
        i++;
    }
}

void carregarBiblioteca(struct LivroMagico **biblioteca, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    
    if (arquivo == NULL) {
        printf("Nenhum 'save' encontrado. O inventario comecara vazio.\n");
        return;
    }

    int id_temp;
    
    while (fscanf(arquivo, "%d\n", &id_temp) == 1) {
        
        int posicao_livre = -1;
        for (int i = 0; i < 100; i++) {
            if (biblioteca[i] == NULL) {
                posicao_livre = i;
                break; 
            }
        }

        if (posicao_livre == -1) {
            printf("Aviso: Limite de 100 livros atingido durante o carregamento.\n");
            break;
        }

        struct LivroMagico *novoLivro = (struct LivroMagico *)malloc(sizeof(struct LivroMagico));

        novoLivro->id = id_temp;

        fgets(novoLivro->titulo, 100, arquivo);
        novoLivro->titulo[strcspn(novoLivro->titulo, "\n")] = '\0'; 
        
        descriptografar(novoLivro->titulo);

        fgets(novoLivro->autor.nome, 100, arquivo);
        novoLivro->autor.nome[strcspn(novoLivro->autor.nome, "\n")] = '\0';
        
        fscanf(arquivo, "%d %d %d\n", 
            &novoLivro->autor.data_nascimento.dia, 
            &novoLivro->autor.data_nascimento.mes, 
            &novoLivro->autor.data_nascimento.ano);

        fscanf(arquivo, "%d %d %d\n", 
            &novoLivro->data_escrita.dia, 
            &novoLivro->data_escrita.mes, 
            &novoLivro->data_escrita.ano);

        biblioteca[posicao_livre] = novoLivro;
    }

    fclose(arquivo);
    printf("Dados carregados com sucesso do arquivo: %s\n", nomeArquivo);
}

void criptografar(char* str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] != '\n') { 
            str[i] = (char)(255 - (unsigned char)str[i]);
        }
        i++;
    }
}

void salvarBiblioteca(struct LivroMagico **biblioteca, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "w");
    
    if (arquivo == NULL) {
        printf("Erro fatal: Nao foi possivel criar o arquivo de save.\n");
        return;
    }

    for (int i = 0; i < 100; i++) {
        if (biblioteca[i] != NULL) {
            
            fprintf(arquivo, "%d\n", biblioteca[i]->id);
            
            criptografar(biblioteca[i]->titulo);
            
            fprintf(arquivo, "%s\n", biblioteca[i]->titulo);
            
            descriptografar(biblioteca[i]->titulo);

            fprintf(arquivo, "%s\n", biblioteca[i]->autor.nome);
            
            fprintf(arquivo, "%d %d %d\n", 
                biblioteca[i]->autor.data_nascimento.dia, 
                biblioteca[i]->autor.data_nascimento.mes, 
                biblioteca[i]->autor.data_nascimento.ano);
            
            fprintf(arquivo, "%d %d %d\n", 
                biblioteca[i]->data_escrita.dia, 
                biblioteca[i]->data_escrita.mes, 
                biblioteca[i]->data_escrita.ano);
        }
    }

    fclose(arquivo);
    printf("Inventario salvo com sucesso no arquivo: %s\n", nomeArquivo);
}
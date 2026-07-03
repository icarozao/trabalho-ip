#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H


struct Data {
    int dia;
    int mes;
    int ano;
};


struct Autor {
    char nome[100];
    struct Data data_nascimento;
};

struct LivroMagico {
    int id;
    char titulo[100];
    struct Autor autor;
    struct Data data_escrita;
};


void inicializarVetor(struct LivroMagico **biblioteca);
void cadastrarLivro(struct LivroMagico **biblioteca);
void mostrarLivro(struct LivroMagico **biblioteca, int id);
void listarTitulos(struct LivroMagico **biblioteca);
void editarLivro(struct LivroMagico **biblioteca, int id);
void deletarLivro(struct LivroMagico **biblioteca, int id);

void salvarBiblioteca(struct LivroMagico **biblioteca, const char *nomeArquivo);
void carregarBiblioteca(struct LivroMagico **biblioteca, const char *nomeArquivo);
void criptografar(char* str);
void descriptografar(char* str);

#endif  
#include <stdio.h>
#include <stdlib.h> 
#include <string.h> 

#define TAMANHO_ACERVO 20

struct Livro {
    int codigo;
    char titulo[50];
    char autor[30];
    char area[30];
    int ano;
    char editora[30];
};

void cadastrarLivro(struct Livro acervo[], int *totalLivros);
void imprimirLivros(struct Livro acervo[], int totalLivros);
void pesquisarLivro(struct Livro acervo[], int totalLivros, int codigoBusca);
void ordenarLivros(struct Livro acervo[], int totalLivros);
void limparBuffer(); 

int main() {
    struct Livro acervo[TAMANHO_ACERVO];
    int opcao;
    int totalLivros = 0;

    do {
        printf("\n--- Sistema de Gerenciamento de Livros ---\n");
        printf("1 - Cadastrar novo livro\n");
        printf("2 - Imprimir todos os livros\n");
        printf("3 - Pesquisar livro por codigo\n");
        printf("4 - Ordenar livros por ano de publicacao\n");
        printf("5 - Sair do programa\n");
        printf("----------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        printf("\n");

        switch (opcao) {
            case 1:
                cadastrarLivro(acervo, &totalLivros);
                break;
            case 2:
                imprimirLivros(acervo, totalLivros);
                break;
            case 3:
                if (totalLivros > 0) {
                    int codigoBusca;
                    printf("Digite o CODIGO do livro para pesquisa: ");
                    scanf("%d", &codigoBusca);
                    pesquisarLivro(acervo, totalLivros, codigoBusca);
                } else {
                    printf("O acervo esta vazio.\n");
                }
                break;
            case 4:
                ordenarLivros(acervo, totalLivros);
                break;
            case 5:
                printf("Saindo do programa.\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        }

        if (opcao != 5) {
            printf("\nPressione ENTER para continuar...");
            limparBuffer();
            getchar();
        }

    } while (opcao != 5);

    return 0;
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void cadastrarLivro(struct Livro acervo[], int *totalLivros) {
    if (*totalLivros >= TAMANHO_ACERVO) {
        printf("Acervo cheio! Nao e possivel cadastrar mais livros.\n");
        return;
    }

    int i = *totalLivros;

    printf("--- Cadastro do Livro #%d ---\n", i + 1);

    printf("Codigo (inteiro): ");
    scanf("%d", &acervo[i].codigo);
    limparBuffer(); 
    
    printf("Titulo: ");
    fgets(acervo[i].titulo, sizeof(acervo[i].titulo), stdin);
    acervo[i].titulo[strcspn(acervo[i].titulo, "\n")] = 0; 

    printf("Autor: ");
    fgets(acervo[i].autor, sizeof(acervo[i].autor), stdin);
    acervo[i].autor[strcspn(acervo[i].autor, "\n")] = 0;

    printf("Area: ");
    fgets(acervo[i].area, sizeof(acervo[i].area), stdin);
    acervo[i].area[strcspn(acervo[i].area, "\n")] = 0;
    
    printf("Ano (inteiro): ");
    scanf("%d", &acervo[i].ano);
    limparBuffer();
    
    printf("Editora: ");
    fgets(acervo[i].editora, sizeof(acervo[i].editora), stdin);
    acervo[i].editora[strcspn(acervo[i].editora, "\n")] = 0;

    *totalLivros = *totalLivros + 1; 

    printf("\nLivro cadastrado com sucesso! Total: %d\n", *totalLivros);
}

void imprimirLivros(struct Livro acervo[], int totalLivros) {
    if (totalLivros == 0) {
        printf("O acervo esta vazio. Nada para imprimir.\n");
        return;
    }

    printf("--- Lista de Livros Cadastrados (%d) ---\n", totalLivros);

    for (int i = 0; i < totalLivros; i++) {
        printf("\nLivro #%d:\n", i + 1);
        printf("  Codigo: %d\n", acervo[i].codigo);
        printf("  Titulo: %s\n", acervo[i].titulo);
        printf("  Autor: %s\n", acervo[i].autor);
        printf("  Area: %s\n", acervo[i].area);
        printf("  Ano: %d\n", acervo[i].ano);
        printf("  Editora: %s\n", acervo[i].editora);
    }
    printf("\n--- Fim da Lista ---\n");
}

void pesquisarLivro(struct Livro acervo[], int totalLivros, int codigoBusca) {
    int encontrado = 0;
    int i = 0;

    while (i < totalLivros) {
        if (acervo[i].codigo == codigoBusca) {
            printf("\n--- Livro Encontrado (Codigo: %d) ---\n", codigoBusca);
            printf("Titulo: %s\n", acervo[i].titulo);
            printf("Autor: %s\n", acervo[i].autor);
            printf("Area: %s\n", acervo[i].area);
            printf("Ano: %d\n", acervo[i].ano);
            printf("Editora: %s\n", acervo[i].editora);
            encontrado = 1; 
            break;
        }
        i++;
    }

    if (encontrado == 0) {
        printf("Livro com codigo %d nao encontrado no acervo.\n", codigoBusca);
    }
}

void ordenarLivros(struct Livro acervo[], int totalLivros) {
    if (totalLivros <= 1) {
        printf("Nao ha livros suficientes para ordenar.\n");
        return;
    }

    struct Livro temp;

    for (int i = 0; i < totalLivros - 1; i++) {
        for (int j = 0; j < totalLivros - 1 - i; j++) {
            if (acervo[j].ano > acervo[j+1].ano) {
                temp = acervo[j];
                acervo[j] = acervo[j+1];
                acervo[j+1] = temp;
            }
        }
    }

    printf("Acervo ordenado com sucesso por Ano de Publicacao.\n");
    imprimirLivros(acervo, totalLivros);
}
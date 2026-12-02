#include <stdio.h>

#define ARQUIVO "estoque.dat"

typedef struct {
    int id;
    char nome[50];
    int quantidade;
    float preco;
} Produto;

void exibirMenu(void);

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void exibirMenu(void) {
    printf("\n=== CONTROLE DE ESTOQUE ===\n");
    printf("1 - Inserir produto\n");
    printf("2 - Listar produtos\n");
    printf("3 - Buscar produto por ID\n");
    printf("4 - Ajustar quantidade em estoque\n");
    printf("5 - Ajustar preco\n");
    printf("6 - Remover produto\n");
    printf("7 - Contar produtos\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    int opcao = -1;

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida. Digite um numero entre 0 e 7.\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                printf("Opcao 1 ainda nao implementada.\n");
                break;
            case 2:
                printf("Opcao 2 ainda nao implementada.\n");
                break;
            case 3:
                printf("Opcao 3 ainda nao implementada.\n");
                break;
            case 4:
                printf("Opcao 4 ainda nao implementada.\n");
                break;
            case 5:
                printf("Opcao 5 ainda nao implementada.\n");
                break;
            case 6:
                printf("Opcao 6 ainda nao implementada.\n");
                break;
            case 7:
                printf("Opcao 7 ainda nao implementada.\n");
                break;
            case 0:
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
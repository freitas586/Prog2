#include <stdio.h>
#include <string.h>

#define ARQUIVO "estoque.dat"

typedef struct {
    int id;
    char nome[50];
    int quantidade;
    float preco;
} Produto;

void exibirMenu(void);
int inserirProduto(const char *arquivo, Produto p);
float listarProdutos(const char *arquivo);
int buscarProdutoPorId(const char *arquivo, int id, Produto *resultado);

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void lerLinha(char *buffer, size_t tamanho) {
    if (fgets(buffer, (int)tamanho, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            limparBuffer();
        }
    } else {
        buffer[0] = '\0';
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

int inserirProduto(const char *arquivo, Produto p) {
    if (p.quantidade < 0 || p.preco <= 0.0f) {
        return 0;
    }

    FILE *fp = fopen(arquivo, "ab");
    if (fp == NULL) {
        return 0;
    }

    size_t escritos = fwrite(&p, sizeof(Produto), 1, fp);
    fclose(fp);

    return (escritos == 1) ? 1 : 0;
}

float listarProdutos(const char *arquivo) {
    FILE *fp = fopen(arquivo, "rb");
    if (fp == NULL) {
        printf("Nenhum produto cadastrado.\n");
        return 0.0f;
    }

    Produto p;
    float valorTotal = 0.0f;
    int count = 0;

    while (fread(&p, sizeof(Produto), 1, fp) != 0) {
        if (count == 0) {
            printf("\n%-5s | %-30s | %-10s | %-12s\n",
                   "ID", "Nome", "Quantidade", "Preco");
            printf("-------------------------------------------------------------------\n");
        }
        printf("%-5d | %-30s | %-10d | R$ %.2f\n",
               p.id, p.nome, p.quantidade, p.preco);
        valorTotal += (float)p.quantidade * p.preco;
        count++;
    }

    fclose(fp);

    if (count == 0) {
        printf("Nenhum produto cadastrado.\n");
    }

    return valorTotal;
}

int buscarProdutoPorId(const char *arquivo, int id, Produto *resultado) {
    FILE *fp = fopen(arquivo, "rb");
    if (fp == NULL) {
        return 0;
    }

    Produto p;
    while (fread(&p, sizeof(Produto), 1, fp) != 0) {
        if (p.id == id) {
            if (resultado != NULL) {
                *resultado = p;
            }
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int main(void) {
    int opcao = -1;
    int proximoIdTemp = 1;

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida. Digite um numero entre 0 e 7.\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1: {
                Produto p = {0};

                printf("Nome do produto: ");
                lerLinha(p.nome, sizeof(p.nome));
                if (p.nome[0] == '\0') {
                    printf("Erro: o nome do produto nao pode ser vazio.\n");
                    break;
                }

                printf("Quantidade inicial: ");
                if (scanf("%d", &p.quantidade) != 1) {
                    printf("Erro: quantidade invalida.\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                printf("Preco unitario (R$): ");
                if (scanf("%f", &p.preco) != 1) {
                    printf("Erro: preco invalido.\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                if (p.quantidade < 0 || p.preco <= 0.0f) {
                    printf("Erro: quantidade nao pode ser negativa e preco deve ser maior que zero.\n");
                    break;
                }

                p.id = proximoIdTemp;

                if (inserirProduto(ARQUIVO, p)) {
                    proximoIdTemp++;
                    printf("Produto cadastrado com sucesso! ID gerado: %d\n", p.id);
                } else {
                    printf("Falha ao cadastrar produto.\n");
                }
                break;
            }

            case 2: {
                float total = listarProdutos(ARQUIVO);
                printf("Valor total em estoque: R$ %.2f\n", total);
                break;
            }

            case 3: {
                int id;
                Produto encontrado;

                printf("Digite o ID do produto: ");
                if (scanf("%d", &id) != 1) {
                    printf("Erro: ID invalido.\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                if (buscarProdutoPorId(ARQUIVO, id, &encontrado)) {
                    printf("\nProduto encontrado:\n");
                    printf("ID: %d\n", encontrado.id);
                    printf("Nome: %s\n", encontrado.nome);
                    printf("Quantidade: %d\n", encontrado.quantidade);
                    printf("Preco: R$ %.2f\n", encontrado.preco);
                } else {
                    printf("Produto com ID %d nao encontrado.\n", id);
                }
                break;
            }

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
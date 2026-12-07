#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO "estoque.dat"

typedef struct {
    int id;
    char nome[50];
    int quantidade;
    float preco;
} Produto;

void exibirMenu(void);
FILE *abrirArquivoSeguro(const char *arquivo, const char *modo);
int proximoId(const char *arquivo);
int inserirProduto(const char *arquivo, Produto p);
float listarProdutos(const char *arquivo);
int buscarProdutoPorId(const char *arquivo, int id, Produto *resultado);
int ajustarQuantidade(const char *arquivo, int id, int delta);
int ajustarPreco(const char *arquivo, int id, float novoPreco);
int removerProduto(const char *arquivo, int id);
long contarProdutos(const char *arquivo);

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

FILE *abrirArquivoSeguro(const char *arquivo, const char *modo) {
    FILE *fp = fopen(arquivo, modo);
    if (fp == NULL) {
        fprintf(stderr, "Erro: nao foi possivel abrir o arquivo '%s' no modo '%s'.\n",
                arquivo, modo);
    }
    return fp;
}

int proximoId(const char *arquivo) {
    FILE *fp = fopen(arquivo, "rb");
    if (fp == NULL) {
        return 1;
    }

    Produto p;
    int maiorId = 0;

    while (fread(&p, sizeof(Produto), 1, fp) != 0) {
        if (p.id > maiorId) {
            maiorId = p.id;
        }
    }

    fclose(fp);
    return maiorId + 1;
}

int inserirProduto(const char *arquivo, Produto p) {
    if (p.quantidade < 0 || p.preco <= 0.0f) {
        return 0;
    }

    FILE *fp = abrirArquivoSeguro(arquivo, "ab");
    if (fp == NULL) {
        return 0;
    }

    size_t escritos = fwrite(&p, sizeof(Produto), 1, fp);
    fclose(fp);

    return (escritos == 1) ? 1 : 0;
}

float listarProdutos(const char *arquivo) {
    FILE *fp = abrirArquivoSeguro(arquivo, "rb");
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
    FILE *fp = abrirArquivoSeguro(arquivo, "rb");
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

int ajustarQuantidade(const char *arquivo, int id, int delta) {
    FILE *fp = abrirArquivoSeguro(arquivo, "r+b");
    if (fp == NULL) {
        return 0;
    }

    Produto p;
    while (fread(&p, sizeof(Produto), 1, fp) != 0) {
        if (p.id == id) {
            int nova_quantidade = p.quantidade + delta;
            if (nova_quantidade < 0) {
                printf("Estoque insuficiente.\n");
                fclose(fp);
                return 0;
            }

            if (fseek(fp, -(long)sizeof(Produto), SEEK_CUR) != 0) {
                fclose(fp);
                return 0;
            }

            p.quantidade = nova_quantidade;
            size_t escritos = fwrite(&p, sizeof(Produto), 1, fp);
            fclose(fp);

            return (escritos == 1) ? 1 : 0;
        }
    }

    fclose(fp);
    return 0;
}

int ajustarPreco(const char *arquivo, int id, float novoPreco) {
    if (novoPreco <= 0.0f) {
        return 0;
    }

    FILE *fp = abrirArquivoSeguro(arquivo, "r+b");
    if (fp == NULL) {
        return 0;
    }

    Produto p;
    while (fread(&p, sizeof(Produto), 1, fp) != 0) {
        if (p.id == id) {
            if (fseek(fp, -(long)sizeof(Produto), SEEK_CUR) != 0) {
                fclose(fp);
                return 0;
            }

            if (fseek(fp, (long)offsetof(Produto, preco), SEEK_CUR) != 0) {
                fclose(fp);
                return 0;
            }

            size_t escritos = fwrite(&novoPreco, sizeof(float), 1, fp);
            fclose(fp);

            return (escritos == 1) ? 1 : 0;
        }
    }

    fclose(fp);
    return 0;
}

int removerProduto(const char *arquivo, int id) {
    const char *tempArquivo = "temp.dat";

    FILE *fpOrig = abrirArquivoSeguro(arquivo, "rb");
    if (fpOrig == NULL) {
        return 0;
    }

    FILE *fpTemp = abrirArquivoSeguro(tempArquivo, "wb");
    if (fpTemp == NULL) {
        fclose(fpOrig);
        return 0;
    }

    Produto p;
    int removido = 0;

    while (fread(&p, sizeof(Produto), 1, fpOrig) != 0) {
        if (p.id == id) {
            removido = 1;
        } else {
            if (fwrite(&p, sizeof(Produto), 1, fpTemp) != 1) {
                fclose(fpOrig);
                fclose(fpTemp);
                remove(tempArquivo);
                return 0;
            }
        }
    }

    fclose(fpOrig);
    fclose(fpTemp);

    if (!removido) {
        remove(tempArquivo);
        return 0;
    }

    if (remove(arquivo) != 0) {
        perror("Erro ao remover o arquivo original");
        remove(tempArquivo);
        return 0;
    }

    if (rename(tempArquivo, arquivo) != 0) {
        perror("Erro ao renomear o arquivo temporario");
        return 0;
    }

    return 1;
}

long contarProdutos(const char *arquivo) {
    FILE *fp = abrirArquivoSeguro(arquivo, "rb");
    if (fp == NULL) {
        return 0;
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return 0;
    }

    long totalBytes = ftell(fp);
    fclose(fp);

    if (totalBytes < 0) {
        return 0;
    }

    return totalBytes / (long)sizeof(Produto);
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

                p.id = proximoId(ARQUIVO);

                if (inserirProduto(ARQUIVO, p)) {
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

            case 4: {
                int id, tipo, qtd;
                Produto encontrado;

                printf("Digite o ID do produto para ajustar a quantidade: ");
                if (scanf("%d", &id) != 1) {
                    printf("Erro: ID invalido.\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                if (!buscarProdutoPorId(ARQUIVO, id, &encontrado)) {
                    printf("Produto com ID %d nao encontrado.\n", id);
                    break;
                }

                printf("Produto: %s | Quantidade atual: %d\n",
                       encontrado.nome, encontrado.quantidade);
                printf("Tipo de movimentacao (1 - Entrada / 2 - Saida): ");
                if (scanf("%d", &tipo) != 1 || (tipo != 1 && tipo != 2)) {
                    printf("Erro: opcao de movimentacao invalida.\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                printf("Quantidade: ");
                if (scanf("%d", &qtd) != 1 || qtd <= 0) {
                    printf("Erro: informe uma quantidade maior que zero.\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                int delta = (tipo == 1) ? qtd : -qtd;
                if (ajustarQuantidade(ARQUIVO, id, delta)) {
                    printf("Quantidade atualizada com sucesso! Nova quantidade: %d\n",
                           encontrado.quantidade + delta);
                }
                break;
            }

            case 5: {
                int id;
                float novoPreco;
                Produto encontrado;

                printf("Digite o ID do produto para ajustar o preco: ");
                if (scanf("%d", &id) != 1) {
                    printf("Erro: ID invalido.\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                if (!buscarProdutoPorId(ARQUIVO, id, &encontrado)) {
                    printf("Produto com ID %d nao encontrado.\n", id);
                    break;
                }

                printf("Produto: %s | Preco atual: R$ %.2f\n",
                       encontrado.nome, encontrado.preco);
                printf("Novo preco (R$): ");
                if (scanf("%f", &novoPreco) != 1) {
                    printf("Erro: preco invalido.\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                if (novoPreco <= 0.0f) {
                    printf("Erro: o novo preco deve ser maior que zero.\n");
                    break;
                }

                if (ajustarPreco(ARQUIVO, id, novoPreco)) {
                    printf("Preco atualizado com sucesso para R$ %.2f!\n", novoPreco);
                } else {
                    printf("Falha ao atualizar preco.\n");
                }
                break;
            }

            case 6: {
                int id;
                char confirmacao;
                Produto encontrado;

                printf("Digite o ID do produto a remover: ");
                if (scanf("%d", &id) != 1) {
                    printf("Erro: ID invalido.\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                if (!buscarProdutoPorId(ARQUIVO, id, &encontrado)) {
                    printf("Produto com ID %d nao encontrado.\n", id);
                    break;
                }

                printf("Produto encontrado: ID %d | %s | Qtd: %d | R$ %.2f\n",
                       encontrado.id, encontrado.nome, encontrado.quantidade, encontrado.preco);
                printf("Confirma a remocao deste produto? (s/n): ");
                if (scanf(" %c", &confirmacao) != 1) {
                    limparBuffer();
                    printf("Remocao cancelada.\n");
                    break;
                }
                limparBuffer();

                if (tolower((unsigned char)confirmacao) == 's') {
                    if (removerProduto(ARQUIVO, id)) {
                        printf("Produto removido com sucesso!\n");
                    } else {
                        printf("Nao foi possivel remover o produto.\n");
                    }
                } else {
                    printf("Remocao cancelada.\n");
                }
                break;
            }

            case 7: {
                long totalProdutos = contarProdutos(ARQUIVO);
                printf("Total de produtos cadastrados: %ld\n", totalProdutos);
                break;
            }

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
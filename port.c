#include <stdio.h>
#include <string.h>

struct Produto{
    int codProd;
    char nomeProd[50];
    float valorUnitario;
    int estoque;
};

struct Venda{
    int codProd;
    char nomeProd[50];
    int qtdVendida;
    float valorTotal;
};

int main() {

    int opcao;
    struct Produto p[10];
    struct Venda v[50];
    int totalProdutos = 0;
    int totalVendas = 0;

    do{
        printf("\n======== MENU ========\n");
        printf("1 - Cadastrar Produto\n");
        printf("2 - Listar Produtos\n");
        printf("3 - Vender produto\n");
        printf("4 - Listar Vendas\n");
        printf("5 - Sair\n");
        printf("\nOpcao: ");
        scanf("%i", &opcao);

        switch(opcao){

        case 1:
            if(totalProdutos >= 10){
                printf("\nLista de produtos cheia!\n");
            }else{
                printf("\n-- Cadastro de Produto --\n");
                printf("Codigo: ");
                scanf("%i", &p[totalProdutos].codProd);
                printf("Nome: ");
                scanf("%s", p[totalProdutos].nomeProd);

                printf("Valor unitario: ");
                scanf("%f", &p[totalProdutos].valorUnitario);
                while (p[totalProdutos].valorUnitario <= 0) {
                    printf("Valor invalido! Digite um valor maior que zero: ");
                    scanf("%f", &p[totalProdutos].valorUnitario);
                }

                printf("Estoque: ");
                scanf("%i", &p[totalProdutos].estoque);
                while (p[totalProdutos].estoque < 0) {
                    printf("Estoque invalido! Digite um valor positivo: ");
                    scanf("%i", &p[totalProdutos].estoque);
                }

                totalProdutos++;
                printf("\nProduto cadastrado com sucesso!\n");
            }
            break;

        case 2:
            if (totalProdutos == 0) {
                printf("\nNenhum produto cadastrado ainda.\n");
            } else {
                printf("\n-- Lista de Produtos --\n");
                for (int i = 0; i < totalProdutos; i++) {
                    printf("\nCodigo: %i\n", p[i].codProd);
                    printf("Nome: %s\n", p[i].nomeProd);
                    printf("Valor: R$ %.2f\n", p[i].valorUnitario);
                    printf("Estoque: %i unidades\n", p[i].estoque);
                    printf("------------------------\n");
                }
            }
            break;

        case 3:
            if (totalProdutos == 0) {
                printf("\nNenhum produto cadastrado ainda.\n");
            } else {
                int cod, qtd, indice = -1;

                printf("\n-- Venda de Produto --\n");
                printf("Codigo do produto: ");
                scanf("%i", &cod);

                for (int i = 0; i < totalProdutos; i++) {
                    if (p[i].codProd == cod) {
                        indice = i;
                    }
                }

                if (indice == -1) {
                    printf("\nProduto nao encontrado!\n");
                } else {
                    printf("Produto: %s | Estoque: %i | Valor: R$ %.2f\n", p[indice].nomeProd, p[indice].estoque, p[indice].valorUnitario);
                    printf("Quantidade: ");
                    scanf("%i", &qtd);

                    if (qtd <= 0) {
                        printf("\nQuantidade invalida!\n");
                    } else if (qtd > p[indice].estoque) {
                        printf("\nEstoque insuficiente! Disponivel: %i unidades\n", p[indice].estoque);
                    } else {
                        float totalVenda = qtd * p[indice].valorUnitario;
                        p[indice].estoque -= qtd;

                        v[totalVendas].codProd = p[indice].codProd;
                        strcpy(v[totalVendas].nomeProd, p[indice].nomeProd);
                        v[totalVendas].qtdVendida = qtd;
                        v[totalVendas].valorTotal = totalVenda;
                        totalVendas++;

                        printf("\nVenda realizada!\n");
                        printf("Total: R$ %.2f | Estoque restante: %i\n", totalVenda, p[indice].estoque);
                    }
                }
            }
            break;

        case 4:
            if (totalVendas == 0) {
                printf("\nNenhuma venda registrada ainda.\n");
            } else {
                printf("\n-- Lista de Vendas --\n");
                for (int i = 0; i < totalVendas; i++) {
                    printf("\nVenda %i\n", i + 1);
                    printf("Produto: %s\n", v[i].nomeProd);
                    printf("Quantidade: %i\n", v[i].qtdVendida);
                    printf("Valor total: R$ %.2f\n", v[i].valorTotal);
                    printf("------------------------\n");
                }
            }
            break;

        case 5:
            break;

        default:
            printf("\nOpcao invalida. Tente novamente!\n");
            break;
        }

    } while (opcao != 5);

    return 0;
}
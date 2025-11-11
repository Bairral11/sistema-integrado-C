#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Structs
typedef struct cliente {
    char nome[60];
    char sexo;
    int idade;
} cliente;
typedef struct venda {
    cliente cliente;
    float valorTotal;
    int qtdIntens;
    char franquia;
} venda;
// Funções
void cadastrarVendas(FILE *loja, venda *v, int n_cadastros);
void pesquisarVendas(FILE *loja,char *nome, char *continuar);
void verTodasVendas(FILE *loja,char *fimPrograma);

int main() {
    FILE *loja;    
    cliente *c;
    venda *v;
    int opcao = 0;
    int n_cadastros = 0;
    char continuar;

    do {
        printf("Escolha uma opcao: ");
        printf("\n1. Cadastrar venda(s)\n2. Pesquisar por venda especifica\n3. Ver "
            "todas as vendas\n0. Encerrar o programa \n");
        scanf("%i", &opcao);

        switch (opcao) {
        case 0:
        printf("Encerrando o programa...");
        return 0;
        break;

        case 1:
        // Inserindo quantidade de cadastros
        do{
            do{
                printf("Digite a quantidade de cadastros: ");
                scanf("%i", &n_cadastros);
                if(n_cadastros <= 0){
                    printf("Erro! Quantidade de cadastros deve ser maior que 0.\n");
                }
            }while(n_cadastros <= 0);

            v = (venda *)malloc(n_cadastros * sizeof(venda));
            if(v == NULL){
            printf("Falha ao alocar memoria.\n");
            return 1;
            }

            cadastrarVendas(loja, v, n_cadastros);
            printf("\nGostaria de cadastrar mais vendas (s/n)? ");
            scanf(" %c", &continuar);
        }while(continuar == 's' || continuar == 's');
        free(v);
        break;

        //   case 2:
        //     do{
        //       system("clear");
        //       getchar();
        //       printf("\nDigite o nome do cliente: ");
        //       fgets(nome, sizeof(nome), stdin);
        //       nome[strcspn(nome, "\n")] = '\0';
        //       pesquisarVenda(nome, &continuar);
        //     }while (continuar != 'n');
        //     break;

        //   case 3:
        //     // Informacoes de todas as vendas
        //     break;

        //   default:
        //     printf("Opcao inválida. Tente novamente.\n");
        //     break;
        }
    }while(opcao != 0);

    return 0;
}

void cadastrarVendas(FILE *loja, venda *v, int n_cadastros){
    int erro = 0;
    loja = fopen("loja.txt", "a"); 
    if (loja == NULL)  {
        printf("\nErro ao abrir o arquivo loja.txt\n");
        return;
    }

    for (int i = 0; i < n_cadastros; i++) {
        getchar();
        printf("\nCadastro %i", i + 1);
        printf("\nDigite o nome do cliente: ");
        fgets(v[i].cliente.nome, sizeof(v[i].cliente.nome), stdin);

        printf("Digite o sexo do cliente (M/F/N): ");
        scanf(" %c", &v[i].cliente.sexo);

        printf("Insira a idade do cliente: ");
        scanf("%i", &v[i].cliente.idade);

        printf("Digite o número de itens comprados: ");
        scanf("%i", &v[i].qtdIntens);

        printf("Digite de qual franquia deseja comprar (M/N/P): ");
        scanf(" %c", &v[i].franquia);

        printf("Digite o valor total da venda: ");
        scanf("%f", &v[i].valorTotal);
    }
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cliente{
    char nome[60];
    char sexo;
    int idade;
}cliente;
typedef struct venda{
    cliente cliente;
    int qtdItens;
    char franquia;
    float valorTotal;
}venda;

void cadastrarVendas(FILE *loja, venda *v, int n_cadastros);
void pesquisarVendas(FILE *loja, char *nomeBusca);
void verTodasVendas(FILE *loja, char *fimPrograma);

int main(){
    FILE *loja;    
    cliente *c;
    venda *v;
    int opcao = 0;
    int n_cadastros = 0;
    char nome_busca[60];
    char continuar;

    do{
        printf("Escolha uma opcao: ");
        printf("\n1. Cadastrar venda(s)\n2. Pesquisar por venda especifica\n3. Ver "
            "todas as vendas\n0. Encerrar o programa \n");
        scanf("%i", &opcao);

        switch(opcao){
            case 1:
                do{
                    do{
                        printf("Digite a quantidade de cadastros: ");
                        scanf("%i", &n_cadastros);
                        if(n_cadastros < 0){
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

                }while(continuar == 's' || continuar == 'S');

                free(v);
                break;

            case 2:
                do{
                    getchar();
                    printf("\nDigite o nome do cliente: ");
                    fgets(nome_busca, sizeof(nome_busca), stdin);
                    nome_busca[strcspn(nome_busca, "\n")] = '\0';

                    pesquisarVendas(loja, nome_busca);

                    printf("Deseja pesquisar algum outro cliente (s/n)? ");
                    scanf(" %c", &continuar);

                }while(continuar == 's' || continuar == 'S');
                break;

            case 3:
                // Informacoes de todas as vendas
                break;

            case 0:
                printf("Encerrando o programa...");
                return 0;
                break;

            default:
                printf("Opcao inválida. Tente novamente.\n");
                break;
        }
    }while(opcao != 0);

    return 0;
}

void cadastrarVendas(FILE *loja, venda *v, int n_cadastros){
    int tam = 0;
    loja = fopen("loja.txt", "a"); 
    if(loja == NULL){
        printf("\nErro ao abrir o arquivo loja.txt\n");
        return;
    }

    for(int i = 0; i < n_cadastros; i++){
        
        getchar();
        printf("\nDigite o nome do cliente: ");
        fgets(v[i].cliente.nome, sizeof(v[i].cliente.nome), stdin);
        tam = strlen(v[i].cliente.nome) - 1;
        if(tam < 3){
            printf("Nome inválido. Pressione enter para iniciar seu cadastro novamente.");
            i--;
            continue;
        }

        printf("Digite o sexo do cliente (M/F/N): ");
        scanf(" %c", &v[i].cliente.sexo);
        if(v[i].cliente.sexo != 'M' && v[i].cliente.sexo != 'm' && v[i].cliente.sexo != 'F' && v[i].cliente.sexo != 'f' && v[i].cliente.sexo != 'N' && v[i].cliente.sexo != 'n'){
            printf("Sexo inválido. Pressione enter para iniciar seu cadastro novamente.");
            i--;
            continue;
        }        

        printf("Insira a idade do cliente: ");
        scanf("%i", &v[i].cliente.idade);
        if(v[i].cliente.idade < 0){
            printf("Idade inválida. Pressione enter para iniciar seu cadastro novamente.");
            i--;
            continue;
        }

        printf("Digite o número de itens comprados: ");
        scanf("%i", &v[i].qtdItens);
        if(v[i].qtdItens < 0){
            printf("Quantidade de itens inválida. Pressione enter para iniciar seu cadastro novamente.");
            i--;
            continue;
        }

        printf("Digite de qual franquia deseja comprar (M/N/P): ");
        scanf(" %c", &v[i].franquia);
        if(v[i].franquia != 'M' && v[i].franquia != 'm' && v[i].franquia != 'N' && v[i].franquia != 'n' && v[i].franquia != 'P' && v[i].franquia != 'p'){
            printf("Franquia inválida. Pressione enter para iniciar seu cadastro novamente.");
            i--;
            continue;
        }

        printf("Digite o valor total da venda: ");
        scanf("%f", &v[i].valorTotal);
        if(v[i].valorTotal < 0){
            printf("Valor de venda inválido. Pressione enter para iniciar seu cadastro novamente.");
            i--;
            continue;
        }

        fprintf(loja, "Nome: %s", v[i].cliente.nome);
        fprintf(loja, "Sexo: %c\n", v[i].cliente.sexo);
        fprintf(loja, "Idade: %i\n", v[i].cliente.idade);
        fprintf(loja, "Qtd_Itens: %i\n", v[i].qtdItens);
        fprintf(loja, "Franquia: %c\n", v[i].franquia);
        fprintf(loja, "Valor: R$ %.2f\n\n", v[i].valorTotal);

        printf("\nSeu cadastro foi concluído com sucesso!"); 
    }
    fclose(loja);
}

void pesquisarVendas(FILE *loja, char *nomeBusca){
    char linhas[100];
    float nCadastros = 0;
    float somaValor = 0;
    float media;
    int qtdItens;
    char franquia;
    float valor;

    loja = fopen("loja.txt", "r"); 
    if(loja == NULL){
        printf("\nErro ao abrir o arquivo loja.txt\n");
        return;
    }

    while(fgets(linhas, sizeof(linhas), loja) != NULL){
        if(strstr(linhas, nomeBusca) != NULL){
            nCadastros++;
            
            fgets(linhas, sizeof(linhas), loja);
            fgets(linhas, sizeof(linhas), loja);

            fgets(linhas, sizeof(linhas), loja);
            sscanf(linhas, "Qtd_Itens: %i", &qtdItens);

            fgets(linhas, sizeof(linhas), loja);
            sscanf(linhas, "Franquia: %c", &franquia);

            fgets(linhas, sizeof(linhas), loja);
            sscanf(linhas, "Valor: R$ %f", &valor);

            somaValor += valor;

            printf("\nNome: %s\n", nomeBusca);
            printf("Quantidade de itens: %i\n", qtdItens);
            printf("Franquia: %c\n", franquia);
            printf("Valor total: R$ %.2f\n", valor);
        }
    }

    if(nCadastros > 0){
        media = somaValor / nCadastros;
        printf("\nNúmero de compras cadastradas no nome %s: %.0f\n", nomeBusca, nCadastros);
        printf("Media dos valores das compras de %s: R$ %.2f\n", nomeBusca, media);
    }
    else{
        printf("\nNenhum compra registrada no nome de %s.\n", nomeBusca);
    }
    fclose(loja);
}
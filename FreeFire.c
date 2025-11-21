#include <stdio.h>  
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NOME 50
#define TIPO 30
#define TAMANHO_MAX 10

typedef struct {
    char nome[NOME]; 
    char categoria[TIPO];
    int quantidade;
} Item;

Item mochila[TAMANHO_MAX];    
int totalItens = 0;         

void menu(){
    printf("\n---------- FREE FIRE ----------\n");
    printf("1 - adicionar item\n");
    printf("2 - remover item\n");
    printf("3 - pesquisar item\n");
    printf("4 - listar itens\n");
    printf("0 - Sair\n");
    printf("-------------------------------\n");
    printf("Digite a opção desejada: \n\n");
}

void limparBuffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void cadastrarItem(){
    printf("Digite o item que deseja inserir na mochila: \n");
    fgets(mochila[totalItens].nome, NOME, stdin);
    mochila[totalItens].nome[strcspn(mochila[totalItens].nome, "\n")] = '\0';
    
    printf("Digite o tipo/categoria do item: \n");
    fgets(mochila[totalItens].categoria, TIPO, stdin);
    mochila[totalItens].categoria[strcspn(mochila[totalItens].categoria, "\n")] = '\0';

    printf("Quantos são? \n");
    scanf("%d", &mochila[totalItens].quantidade);
    limparBuffer();

    totalItens++;
    printf("Item adicionado com sucesso!\n");
}

int buscarItem(const char *textoBuscar){
    for(int i = 0; i < totalItens; i++){
        if (strcmp(mochila[i].nome, textoBuscar) == 0){
            printf("Nome: %s | Tipo: %s | Quantidade: %d\n", mochila[i].nome, mochila[i].categoria, mochila[i].quantidade);
            return i;
        }
    }
    printf("Item não encontrado na lista.\n");
    return -1;
}

void removerItem(const char *textoRemover){
    int pos = buscarItem(textoRemover);

    if (pos != -1) {
        for (int i = pos; i < totalItens - 1; i++) {
            mochila[i] = mochila[i + 1];
        }
        totalItens--;
        printf("`%s` removido da lista.\n", textoRemover);
    }
}

void pesquisarItem(const char *textoBuscar){
    int pos = buscarItem(textoBuscar);
    
    if (pos != -1){
        printf("\nItem encontrado:\n");
        printf("Nome: %s | Tipo: %s | Quantidade: %d\n\n", 
               mochila[pos].nome, mochila[pos].categoria, mochila[pos].quantidade);
    }
}

void listarItens(){
    if (totalItens == 0){
        printf("Lista vazia.\n");
        return;
    }
    printf("\nLista de itens:\n");
    for(int i = 0; i < totalItens; i++){
        printf("%d - Nome: %s | Tipo: %s | Quantidade: %d\n", 
               i+1, mochila[i].nome, mochila[i].categoria, mochila[i].quantidade);
    }
    printf("\n");
}

int main(){
    int opcao;
    char textoRemover[NOME];
    char textoBuscar[NOME];

    do{
        menu();
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao){
            case 1:
                if (totalItens < TAMANHO_MAX){
                    cadastrarItem();
                } else {  
                    printf("Lista cheia, não é possível inserir um novo item.\n");
                }
                break;

            case 2:
                printf("Nome do item que deseja remover da lista.\n");
                fgets(textoRemover, NOME, stdin);
                textoRemover[strcspn(textoRemover, "\n")] = '\0';
                removerItem(textoRemover);
                break;
            
            case 3:
                printf("Nome do item que deseja pesquisar na lista.\n");
                fgets(textoBuscar, NOME, stdin);
                textoBuscar[strcspn(textoBuscar, "\n")] = '\0';
                pesquisarItem(textoBuscar);
                break;

            case 4:
                listarItens();
                break;

            case 0:
                printf("Saindo...\n");
                break;
        
            default:
                printf("Opção inválida!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}

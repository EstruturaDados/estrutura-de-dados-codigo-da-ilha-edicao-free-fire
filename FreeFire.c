#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

// Código da Ilha – Edição Free Fire
// Nível: Mestre
// Implementação completa: inventário com até 10 itens, ordenação (insertion sort) por
// nome/tipo/prioridade, busca binária por nome (requer ordenação por nome), e menu interativo.

#define MAX_ITENS 10
#define MAX_NOME 50
#define MAX_TIPO 30

typedef struct {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int quantidade;
    int prioridade; // 1 (menor) .. 5 (maior)
} Item;

typedef enum {
    CRIT_NOME = 1,
    CRIT_TIPO = 2,
    CRIT_PRIORIDADE = 3
} CriterioOrdenacao;

static Item mochila[MAX_ITENS];
static int numItens = 0;
static long comparacoes = 0; // contador para análise de performance na ordenação
static bool ordenadaPorNome = false;

// Helpers
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    // remove newline
    size_t ln = strcspn(buf, "\n");
    buf[ln] = '\0';
}

void limparTela(void) {
    for (int i = 0; i < 50; ++i) putchar('\n');
}

void listarItens(void) {
    if (numItens == 0) {
        puts("\nMochila vazia. Nada a listar.\n");
        return;
    }

    printf("\n%-3s | %-*s | %-*s | %-10s | %-9s\n","#", MAX_NOME-1, "NOME", MAX_TIPO-1, "TIPO", "QUANTIDADE", "PRIORIDADE");
    puts("-------------------------------------------------------------------------------");
    for (int i = 0; i < numItens; ++i) {
        printf("%3d | %-*s | %-*s | %10d | %9d\n",
               i+1, MAX_NOME-1, mochila[i].nome, MAX_TIPO-1, mochila[i].tipo,
               mochila[i].quantidade, mochila[i].prioridade);
    }
    putchar('\n');
}

// insertion sort supporting different criteria
void insertionSort(CriterioOrdenacao criterio) {
    comparacoes = 0;
    for (int i = 1; i < numItens; ++i) {
        Item key = mochila[i];
        int j = i - 1;

        if (criterio == CRIT_NOME) {
            while (j >= 0 && (++comparacoes, strcmp(mochila[j].nome, key.nome) > 0)) {
                mochila[j+1] = mochila[j];
                j--;
            }
        } else if (criterio == CRIT_TIPO) {
            while (j >= 0 && (++comparacoes, strcmp(mochila[j].tipo, key.tipo) > 0)) {
                mochila[j+1] = mochila[j];
                j--;
            }
        } else { // CRIT_PRIORIDADE: da maior prioridade para a menor
            while (j >= 0 && (++comparacoes, mochila[j].prioridade < key.prioridade)) {
                mochila[j+1] = mochila[j];
                j--;
            }
        }
        mochila[j+1] = key;
    }

    ordenadaPorNome = (criterio == CRIT_NOME);
    printf("\nOrdenacao concluida. Comparacoes: %ld\n\n", comparacoes);
}

void menuDeOrdenacao(void) {
    if (numItens == 0) {
        puts("\nMochila vazia. Nao ha itens para ordenar.\n");
        return;
    }

    printf("\nEscolha o criterio de ordenacao:\n");
    printf(" 1 - Nome (A-Z)\n 2 - Tipo (A-Z)\n 3 - Prioridade (Maior->Menor)\n");
    printf("Opcao: ");
    char line[10];
    readLine(line, sizeof(line));
    int opt = atoi(line);
    if (opt < 1 || opt > 3) {
        puts("Opcao invalida. Voltando ao menu principal.\n");
        return;
    }
    insertionSort((CriterioOrdenacao)opt);
}

void inserirItem(void) {
    if (numItens >= MAX_ITENS) {
        puts("\nMochila cheia. Remova um item antes de inserir outro.\n");
        return;
    }

    Item it;
    printf("\nNome do item: ");
    readLine(it.nome, sizeof(it.nome));
    if (it.nome[0] == '\0') {
        puts("Nome vazio. Insercao cancelada.\n");
        return;
    }

    printf("Tipo do item: ");
    readLine(it.tipo, sizeof(it.tipo));
    if (it.tipo[0] == '\0') strcpy(it.tipo, "Desconhecido");

    char line[20];
    printf("Quantidade: ");
    readLine(line, sizeof(line));
    it.quantidade = atoi(line);
    if (it.quantidade <= 0) it.quantidade = 1;

    printf("Prioridade (1-5): ");
    readLine(line, sizeof(line));
    it.prioridade = atoi(line);
    if (it.prioridade < 1) it.prioridade = 1;
    if (it.prioridade > 5) it.prioridade = 5;

    mochila[numItens++] = it;
    ordenadaPorNome = false;
    puts("\nItem inserido com sucesso.\n");
}

void removerItem(void) {
    if (numItens == 0) {
        puts("\nMochila vazia. Nao ha itens para remover.\n");
        return;
    }

    char nomeBusca[MAX_NOME];
    printf("\nDigite o nome do item a remover: ");
    readLine(nomeBusca, sizeof(nomeBusca));
    if (nomeBusca[0] == '\0') {
        puts("Nome vazio. Remocao cancelada.\n");
        return;
    }

    int idx = -1;
    for (int i = 0; i < numItens; ++i) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) { idx = i; break; }
    }

    if (idx == -1) {
        puts("Item nao encontrado.\n");
        return;
    }

    for (int j = idx; j < numItens - 1; ++j) mochila[j] = mochila[j+1];
    numItens--;
    ordenadaPorNome = false;
    puts("Item removido com sucesso.\n");
}

void buscaBinariaPorNome(void) {
    if (numItens == 0) {
        puts("\nMochila vazia. Nada a buscar.\n");
        return;
    }
    if (!ordenadaPorNome) {
        puts("\nA busca binaria exige que a mochila esteja ordenada por nome.\n");
        puts("Ordene por nome antes de usar a busca binaria.\n");
        return;
    }

    char chave[MAX_NOME];
    printf("\nDigite o nome do item a buscar (busca binaria): ");
    readLine(chave, sizeof(chave));
    if (chave[0] == '\0') {
        puts("Busca cancelada.\n");
        return;
    }

    int left = 0, right = numItens - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(chave, mochila[mid].nome);
        if (cmp == 0) {
            printf("\nItem encontrado (posicao %d):\n", mid+1);
            printf(" Nome: %s\n Tipo: %s\n Quantidade: %d\n Prioridade: %d\n\n",
                   mochila[mid].nome, mochila[mid].tipo, mochila[mid].quantidade, mochila[mid].prioridade);
            return;
        } else if (cmp > 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    puts("Item nao encontrado pela busca binaria.\n");
}

// Busca sequencial (para o nivel Aventureiro)
void buscaSequencialPorNome(void) {
    if (numItens == 0) {
        puts("\nMochila vazia. Nada a buscar.\n");
        return;
    }

    char chave[MAX_NOME];
    printf("\nDigite o nome do item a buscar (busca sequencial): ");
    readLine(chave, sizeof(chave));
    if (chave[0] == '\0') {
        puts("Busca cancelada.\n");
        return;
    }

    for (int i = 0; i < numItens; ++i) {
        if (strcmp(mochila[i].nome, chave) == 0) {
            printf("\nItem encontrado (posicao %d):\n", i+1);
            printf(" Nome: %s\n Tipo: %s\n Quantidade: %d\n Prioridade: %d\n\n",
                   mochila[i].nome, mochila[i].tipo, mochila[i].quantidade, mochila[i].prioridade);
            return;
        }
    }
    puts("Item nao encontrado pela busca sequencial.\n");
}

void exibirMenu(void) {
    printf("--- Codigo da Ilha: Mochila (Nivel Mestre) ---\n");
    printf("Itens atuais: %d/%d\n", numItens, MAX_ITENS);
    printf("Ordenada por nome: %s\n", ordenadaPorNome ? "SIM" : "NAO");
    puts("\nEscolha uma opcao:");
    puts(" 1 - Adicionar um item");
    puts(" 2 - Remover um item");
    puts(" 3 - Listar todos os itens");
    puts(" 4 - Ordenar os itens por criterio (nome, tipo, prioridade)");
    puts(" 5 - Realizar busca binaria por nome (requer ordenacao por nome)");
    puts(" 6 - Realizar busca sequencial por nome (Aventureiro)");
    puts(" 0 - Sair");
    printf("Opcao: ");
}

int main(void) {
    char line[16];
    while (1) {
        exibirMenu();
        readLine(line, sizeof(line));
        int opt = atoi(line);

        switch (opt) {
            case 1: inserirItem(); break;
            case 2: removerItem(); break;
            case 3: listarItens(); break;
            case 4: menuDeOrdenacao(); break;
            case 5: buscaBinariaPorNome(); break;
            case 6: buscaSequencialPorNome(); break;
            case 0: puts("\nSaindo... Boa sorte na ilha!"); return 0;
            default: puts("\nOpcao invalida. Tente novamente.\n"); break;
        }
    }
    return 0;
}

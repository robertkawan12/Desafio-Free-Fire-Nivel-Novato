#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITENS 100

// =============================
// STRUCTS
// =============================
typedef struct
{
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

typedef struct No
{
    Item dados;
    struct No *proximo;
} No;

// =============================
// VARIÁVEIS GLOBAIS
// =============================
Item mochilaVetor[MAX_ITENS];
int totalItensVetor = 0;

No *mochilaLista = NULL;

// Contadores de comparações
int comparacoesSequencial = 0;
int comparacoesBinaria = 0;

// =============================
// FUNÇÕES VETOR
// =============================
void inserirItemVetor(Item novo)
{
    if (totalItensVetor < MAX_ITENS)
    {
        mochilaVetor[totalItensVetor++] = novo;
        printf("Item inserido no vetor!\n");
    }
    else
    {
        printf("Mochila (vetor) cheia!\n");
    }
}

void removerItemVetor(char nome[])
{
    for (int i = 0; i < totalItensVetor; i++)
    {
        if (strcmp(mochilaVetor[i].nome, nome) == 0)
        {
            for (int j = i; j < totalItensVetor - 1; j++)
            {
                mochilaVetor[j] = mochilaVetor[j + 1];
            }
            totalItensVetor--;
            printf("Item removido do vetor!\n");
            return;
        }
    }
    printf("Item nao encontrado no vetor!\n");
}

void listarItensVetor()
{
    if (totalItensVetor == 0)
    {
        printf("Mochila (vetor) vazia!\n");
        return;
    }
    for (int i = 0; i < totalItensVetor; i++)
    {
        printf("[%d] Nome: %s | Tipo: %s | Quantidade: %d\n",
               i + 1, mochilaVetor[i].nome, mochilaVetor[i].tipo, mochilaVetor[i].quantidade);
    }
}

int buscarSequencialVetor(char nome[])
{
    comparacoesSequencial = 0;
    for (int i = 0; i < totalItensVetor; i++)
    {
        comparacoesSequencial++;
        if (strcmp(mochilaVetor[i].nome, nome) == 0)
        {
            return i;
        }
    }
    return -1;
}

void ordenarVetor()
{
    for (int i = 0; i < totalItensVetor - 1; i++)
    {
        for (int j = i + 1; j < totalItensVetor; j++)
        {
            if (strcmp(mochilaVetor[i].nome, mochilaVetor[j].nome) > 0)
            {
                Item temp = mochilaVetor[i];
                mochilaVetor[i] = mochilaVetor[j];
                mochilaVetor[j] = temp;
            }
        }
    }
    printf("Itens no vetor ordenados por nome!\n");
}

int buscarBinariaVetor(char nome[])
{
    int inicio = 0, fim = totalItensVetor - 1;
    comparacoesBinaria = 0;

    while (inicio <= fim)
    {
        int meio = (inicio + fim) / 2;
        comparacoesBinaria++;

        int cmp = strcmp(mochilaVetor[meio].nome, nome);
        if (cmp == 0)
        {
            return meio;
        }
        else if (cmp < 0)
        {
            inicio = meio + 1;
        }
        else
        {
            fim = meio - 1;
        }
    }
    return -1;
}

// =============================
// FUNÇÕES LISTA ENCADEADA
// =============================
void inserirItemLista(Item novo)
{
    No *novoNo = (No *)malloc(sizeof(No));
    novoNo->dados = novo;
    novoNo->proximo = mochilaLista;
    mochilaLista = novoNo;
    printf("Item inserido na lista!\n");
}

void removerItemLista(char nome[])
{
    No *atual = mochilaLista, *anterior = NULL;
    while (atual != NULL)
    {
        if (strcmp(atual->dados.nome, nome) == 0)
        {
            if (anterior == NULL)
            {
                mochilaLista = atual->proximo;
            }
            else
            {
                anterior->proximo = atual->proximo;
            }
            free(atual);
            printf("Item removido da lista!\n");
            return;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    printf("Item nao encontrado na lista!\n");
}

void listarItensLista()
{
    if (mochilaLista == NULL)
    {
        printf("Mochila (lista) vazia!\n");
        return;
    }
    No *atual = mochilaLista;
    int i = 1;
    while (atual != NULL)
    {
        printf("[%d] Nome: %s | Tipo: %s | Quantidade: %d\n",
               i++, atual->dados.nome, atual->dados.tipo, atual->dados.quantidade);
        atual = atual->proximo;
    }
}

No *buscarSequencialLista(char nome[])
{
    comparacoesSequencial = 0;
    No *atual = mochilaLista;
    while (atual != NULL)
    {
        comparacoesSequencial++;
        if (strcmp(atual->dados.nome, nome) == 0)
        {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

// =============================
// MENU
// =============================
Item criarItem()
{
    Item novo;
    printf("Nome: ");
    scanf(" %[^\n]", novo.nome);
    printf("Tipo: ");
    scanf(" %[^\n]", novo.tipo);
    printf("Quantidade: ");
    scanf("%d", &novo.quantidade);
    return novo;
}

void menuVetor()
{
    int opc;
    char nome[30];
    do
    {
        printf("\n=== Mochila (Vetor) ===\n");
        printf("1. Inserir item\n2. Remover item\n3. Listar itens\n4. Buscar sequencial\n5. Ordenar\n6. Buscar binaria\n0. Voltar\nOpcao: ");
        scanf("%d", &opc);

        switch (opc)
        {
        case 1:
            inserirItemVetor(criarItem());
            break;
        case 2:
            printf("Nome para remover: ");
            scanf(" %[^\n]", nome);
            removerItemVetor(nome);
            break;
        case 3:
            listarItensVetor();
            break;
        case 4:
            printf("Nome para buscar: ");
            scanf(" %[^\n]", nome);
            if (buscarSequencialVetor(nome) != -1)
                printf("Item encontrado! Comparacoes: %d\n", comparacoesSequencial);
            else
                printf("Item nao encontrado. Comparacoes: %d\n", comparacoesSequencial);
            break;
        case 5:
            ordenarVetor();
            break;
        case 6:
            printf("Nome para buscar (binaria): ");
            scanf(" %[^\n]", nome);
            if (buscarBinariaVetor(nome) != -1)
                printf("Item encontrado! Comparacoes: %d\n", comparacoesBinaria);
            else
                printf("Item nao encontrado. Comparacoes: %d\n", comparacoesBinaria);
            break;
        }
    } while (opc != 0);
}

void menuLista()
{
    int opc;
    char nome[30];
    do
    {
        printf("\n=== Mochila (Lista Encadeada) ===\n");
        printf("1. Inserir item\n2. Remover item\n3. Listar itens\n4. Buscar sequencial\n0. Voltar\nOpcao: ");
        scanf("%d", &opc);

        switch (opc)
        {
        case 1:
            inserirItemLista(criarItem());
            break;
        case 2:
            printf("Nome para remover: ");
            scanf(" %[^\n]", nome);
            removerItemLista(nome);
            break;
        case 3:
            listarItensLista();
            break;
        case 4:
            printf("Nome para buscar: ");
            scanf(" %[^\n]", nome);
            if (buscarSequencialLista(nome) != NULL)
                printf("Item encontrado! Comparacoes: %d\n", comparacoesSequencial);
            else
                printf("Item nao encontrado. Comparacoes: %d\n", comparacoesSequencial);
            break;
        }
    } while (opc != 0);
}

int main()
{
    int opc;
    do
    {
        printf("\n=== SISTEMA DE MOCHILA ===\n");
        printf("1. Usar vetor\n2. Usar lista encadeada\n0. Sair\nOpcao: ");
        scanf("%d", &opc);

        switch (opc)
        {
        case 1:
            menuVetor();
            break;
        case 2:
            menuLista();
            break;
        }
    } while (opc != 0);

    return 0;
}

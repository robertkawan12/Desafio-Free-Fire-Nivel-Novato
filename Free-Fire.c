#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITENS 10

// Definição da struct Item
typedef struct
{
    char nome[30];  // Nome do item (ex: AK-47, Kit Médico)
    char tipo[20];  // Tipo do item (ex: arma, munição, cura)
    int quantidade; // Quantidade disponível
} Item;

// Vetor global para armazenar os itens da mochila
Item mochila[MAX_ITENS];
int totalItens = 0;

// Função para cadastrar um novo item
void inserirItem()
{
    if (totalItens >= MAX_ITENS)
    {
        printf("\n⚠️ Mochila cheia! Não é possível adicionar mais itens.\n");
        return;
    }

    Item novo;
    printf("\nDigite o nome do item: ");
    scanf(" %[^\n]", novo.nome); // Lê string com espaço
    printf("Digite o tipo do item (arma, munição, cura, etc): ");
    scanf(" %[^\n]", novo.tipo);
    printf("Digite a quantidade: ");
    scanf("%d", &novo.quantidade);

    mochila[totalItens] = novo;
    totalItens++;

    printf("\n✅ Item adicionado com sucesso!\n");
}

// Função para remover item pelo nome
void removerItem()
{
    if (totalItens == 0)
    {
        printf("\n⚠️ A mochila está vazia, não há itens para remover.\n");
        return;
    }

    char nomeRemover[30];
    printf("\nDigite o nome do item a remover: ");
    scanf(" %[^\n]", nomeRemover);

    int encontrado = -1;
    for (int i = 0; i < totalItens; i++)
    {
        if (strcmp(mochila[i].nome, nomeRemover) == 0)
        {
            encontrado = i;
            break;
        }
    }

    if (encontrado != -1)
    {
        // Desloca os itens para preencher o espaço removido
        for (int j = encontrado; j < totalItens - 1; j++)
        {
            mochila[j] = mochila[j + 1];
        }
        totalItens--;
        printf("\n🗑️ Item removido com sucesso!\n");
    }
    else
    {
        printf("\n❌ Item não encontrado na mochila.\n");
    }
}

// Função para listar todos os itens
void listarItens()
{
    if (totalItens == 0)
    {
        printf("\n📭 Mochila vazia.\n");
        return;
    }

    printf("\n📦 Itens na mochila:\n");
    for (int i = 0; i < totalItens; i++)
    {
        printf("🔹 Nome: %s | Tipo: %s | Quantidade: %d\n",
               mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
}

// Função para buscar item pelo nome (busca sequencial)
void buscarItem()
{
    if (totalItens == 0)
    {
        printf("\n📭 Mochila vazia.\n");
        return;
    }

    char nomeBuscar[30];
    printf("\nDigite o nome do item a buscar: ");
    scanf(" %[^\n]", nomeBuscar);

    for (int i = 0; i < totalItens; i++)
    {
        if (strcmp(mochila[i].nome, nomeBuscar) == 0)
        {
            printf("\n🔎 Item encontrado:\n");
            printf("Nome: %s | Tipo: %s | Quantidade: %d\n",
                   mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
            return;
        }
    }

    printf("\n❌ Item não encontrado na mochila.\n");
}

// Função principal
int main()
{
    int opcao;

    do
    {
        printf("\n===== MOCHILA VIRTUAL - CÓDIGO DA ILHA =====\n");
        printf("1. Adicionar item\n");
        printf("2. Remover item\n");
        printf("3. Listar itens\n");
        printf("4. Buscar item\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            inserirItem();
            listarItens();
            break;
        case 2:
            removerItem();
            listarItens();
            break;
        case 3:
            listarItens();
            break;
        case 4:
            buscarItem();
            break;
        case 0:
            printf("\n🏝️ Saindo da mochila virtual... até a próxima!\n");
            break;
        default:
            printf("\n⚠️ Opção inválida, tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}

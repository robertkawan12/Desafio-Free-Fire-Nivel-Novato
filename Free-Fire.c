#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20
#define TAM_NOME 30
#define TAM_TIPO 20

typedef struct
{
    char nome[TAM_NOME];
    char tipo[TAM_TIPO];
    int prioridade;
} Componente;

int comparacoes = 0;

void limparBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void cadastrarComponentes(Componente componentes[], int *quantidade)
{
    printf("=== CADASTRO DE COMPONENTES ===\n");
    printf("Quantos componentes deseja cadastrar? (max %d): ", MAX_COMPONENTES);
    scanf("%d", quantidade);
    limparBuffer();

    if (*quantidade > MAX_COMPONENTES)
    {
        *quantidade = MAX_COMPONENTES;
    }

    for (int i = 0; i < *quantidade; i++)
    {
        printf("\nComponente %d:\n", i + 1);

        printf("Nome: ");
        fgets(componentes[i].nome, TAM_NOME, stdin);
        componentes[i].nome[strcspn(componentes[i].nome, "\n")] = '\0';

        printf("Tipo (controle, suporte, propulsao): ");
        fgets(componentes[i].tipo, TAM_TIPO, stdin);
        componentes[i].tipo[strcspn(componentes[i].tipo, "\n")] = '\0';

        printf("Prioridade (1-10): ");
        scanf("%d", &componentes[i].prioridade);
        limparBuffer();

        while (componentes[i].prioridade < 1 || componentes[i].prioridade > 10)
        {
            printf("Prioridade invalida! Digite entre 1 e 10: ");
            scanf("%d", &componentes[i].prioridade);
            limparBuffer();
        }
    }
}

void mostrarComponentes(Componente componentes[], int quantidade)
{
    printf("\n=== COMPONENTES CADASTRADOS ===\n");
    printf("%-30s %-20s %-10s\n", "NOME", "TIPO", "PRIORIDADE");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < quantidade; i++)
    {
        printf("%-30s %-20s %-10d\n",
               componentes[i].nome,
               componentes[i].tipo,
               componentes[i].prioridade);
    }
}

void bubbleSortPorNome(Componente componentes[], int quantidade)
{
    comparacoes = 0;
    clock_t inicio = clock();

    for (int i = 0; i < quantidade - 1; i++)
    {
        for (int j = 0; j < quantidade - i - 1; j++)
        {
            comparacoes++;
            if (strcmp(componentes[j].nome, componentes[j + 1].nome) > 0)
            {
                Componente temp = componentes[j];
                componentes[j] = componentes[j + 1];
                componentes[j + 1] = temp;
            }
        }
    }

    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

    printf("\nBubble Sort concluido!\n");
    printf("Comparacoes: %d\n", comparacoes);
    printf("Tempo de execucao: %.6f segundos\n", tempo);
}

void insertionSortPorTipo(Componente componentes[], int quantidade)
{
    comparacoes = 0;
    clock_t inicio = clock();

    for (int i = 1; i < quantidade; i++)
    {
        Componente chave = componentes[i];
        int j = i - 1;

        while (j >= 0)
        {
            comparacoes++;
            if (strcmp(componentes[j].tipo, chave.tipo) > 0)
            {
                componentes[j + 1] = componentes[j];
                j--;
            }
            else
            {
                break;
            }
        }
        componentes[j + 1] = chave;
    }

    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

    printf("\nInsertion Sort concluido!\n");
    printf("Comparacoes: %d\n", comparacoes);
    printf("Tempo de execucao: %.6f segundos\n", tempo);
}

void selectionSortPorPrioridade(Componente componentes[], int quantidade)
{
    comparacoes = 0;
    clock_t inicio = clock();

    for (int i = 0; i < quantidade - 1; i++)
    {
        int min_idx = i;

        for (int j = i + 1; j < quantidade; j++)
        {
            comparacoes++;
            if (componentes[j].prioridade < componentes[min_idx].prioridade)
            {
                min_idx = j;
            }
        }

        if (min_idx != i)
        {
            Componente temp = componentes[i];
            componentes[i] = componentes[min_idx];
            componentes[min_idx] = temp;
        }
    }

    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

    printf("\nSelection Sort concluido!\n");
    printf("Comparacoes: %d\n", comparacoes);
    printf("Tempo de execucao: %.6f segundos\n", tempo);
}

int buscaBinariaPorNome(Componente componentes[], int quantidade, char nomeBusca[])
{
    int esquerda = 0;
    int direita = quantidade - 1;
    int comparacoes_busca = 0;

    while (esquerda <= direita)
    {
        comparacoes_busca++;
        int meio = esquerda + (direita - esquerda) / 2;

        int comparacao = strcmp(componentes[meio].nome, nomeBusca);

        if (comparacao == 0)
        {
            printf("Busca binaria concluida! Comparacoes: %d\n", comparacoes_busca);
            return meio;
        }

        if (comparacao < 0)
        {
            esquerda = meio + 1;
        }
        else
        {
            direita = meio - 1;
        }
    }

    printf("Busca binaria concluida! Comparacoes: %d\n", comparacoes_busca);
    return -1;
}

void medirTempo(void (*algoritmo)(Componente[], int), Componente componentes[], int quantidade)
{
    algoritmo(componentes, quantidade);
}

int main()
{
    Componente componentes[MAX_COMPONENTES];
    int quantidade = 0;
    int opcao;
    int ordenadoPorNome = 0;

    printf("=== SISTEMA DE MONTAGEM DA TORRE DE FUGA ===\n");

    do
    {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Cadastrar componentes\n");
        printf("2. Mostrar componentes\n");
        printf("3. Ordenar por nome (Bubble Sort)\n");
        printf("4. Ordenar por tipo (Insertion Sort)\n");
        printf("5. Ordenar por prioridade (Selection Sort)\n");
        printf("6. Buscar componente por nome (Busca Binaria)\n");
        printf("7. Montagem final da torre\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao)
        {
        case 1:
            cadastrarComponentes(componentes, &quantidade);
            ordenadoPorNome = 0;
            break;

        case 2:
            if (quantidade > 0)
            {
                mostrarComponentes(componentes, quantidade);
            }
            else
            {
                printf("Nenhum componente cadastrado!\n");
            }
            break;

        case 3:
            if (quantidade > 0)
            {
                medirTempo(bubbleSortPorNome, componentes, quantidade);
                ordenadoPorNome = 1;
                mostrarComponentes(componentes, quantidade);
            }
            else
            {
                printf("Nenhum componente para ordenar!\n");
            }
            break;

        case 4:
            if (quantidade > 0)
            {
                medirTempo(insertionSortPorTipo, componentes, quantidade);
                mostrarComponentes(componentes, quantidade);
            }
            else
            {
                printf("Nenhum componente para ordenar!\n");
            }
            break;

        case 5:
            if (quantidade > 0)
            {
                medirTempo(selectionSortPorPrioridade, componentes, quantidade);
                mostrarComponentes(componentes, quantidade);
            }
            else
            {
                printf("Nenhum componente para ordenar!\n");
            }
            break;

        case 6:
            if (quantidade > 0)
            {
                if (ordenadoPorNome)
                {
                    char nomeBusca[TAM_NOME];
                    printf("Digite o nome do componente a buscar: ");
                    fgets(nomeBusca, TAM_NOME, stdin);
                    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

                    int posicao = buscaBinariaPorNome(componentes, quantidade, nomeBusca);

                    if (posicao != -1)
                    {
                        printf("Componente encontrado na posicao %d:\n", posicao + 1);
                        printf("Nome: %s, Tipo: %s, Prioridade: %d\n",
                               componentes[posicao].nome,
                               componentes[posicao].tipo,
                               componentes[posicao].prioridade);
                    }
                    else
                    {
                        printf("Componente '%s' nao encontrado!\n", nomeBusca);
                    }
                }
                else
                {
                    printf("Erro: E necessario ordenar por nome primeiro!\n");
                }
            }
            else
            {
                printf("Nenhum componente para buscar!\n");
            }
            break;

        case 7:
            if (quantidade > 0)
            {
                printf("\n=== MONTAGEM FINAL DA TORRE ===\n");
                printf("Componentes organizados para a fuga:\n");
                mostrarComponentes(componentes, quantidade);

                if (ordenadoPorNome)
                {
                    printf("\nVerificando componente-chave...\n");
                    char componenteChave[] = "chip central";
                    int posicao = buscaBinariaPorNome(componentes, quantidade, componenteChave);

                    if (posicao != -1)
                    {
                        printf("SUCESSO! Componente-chave '%s' encontrado!\n", componenteChave);
                        printf("Torre de fuga montada com sucesso! Prepare-se para escapar!\n");
                    }
                    else
                    {
                        printf("ALERTA! Componente-chave '%s' nao encontrado!\n", componenteChave);
                        printf("A torre nao pode ser ativada sem o componente essencial.\n");
                    }
                }
                else
                {
                    printf("Recomenda-se ordenar por nome para verificacao do componente-chave.\n");
                }
            }
            else
            {
                printf("Nenhum componente para montagem!\n");
            }
            break;

        case 0:
            printf("Saindo do sistema... Boa sorte na fuga!\n");
            break;

        default:
            printf("Opcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}
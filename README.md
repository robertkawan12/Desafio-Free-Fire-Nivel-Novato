# 🎒 Sistema de Mochila em C

Este projeto implementa um sistema de **inventário (mochila)** com duas abordagens diferentes de estrutura de dados:

-   **Vetor (lista sequencial)**
-   **Lista encadeada**

O objetivo é comparar o desempenho entre essas duas estruturas em operações comuns de jogos, como inserção, remoção, listagem e busca de itens.

---

## 🚀 Funcionalidades

### Estrutura Vetor

-   Inserir item
-   Remover item por nome
-   Listar todos os itens
-   Buscar item por nome (busca sequencial)
-   Ordenar os itens por nome (Bubble Sort)
-   Buscar item por nome (busca binária, após ordenar)
-   Contador de comparações exibido em cada busca

### Estrutura Lista Encadeada

-   Inserir item
-   Remover item por nome
-   Listar todos os itens
-   Buscar item por nome (busca sequencial)
-   Contador de comparações exibido em cada busca

---

## 📊 Comparação entre estruturas

-   **Vetor**
    -   Inserção e remoção exigem deslocamento dos elementos.
    -   Permite **busca binária** após ordenar, tornando as pesquisas mais rápidas.
-   **Lista encadeada**
    -   Inserção e remoção são mais simples (não exigem deslocamentos).
    -   Busca sempre é sequencial, mais lenta em grandes conjuntos.

---

## 🖥️ Como executar

1. Compile o código (exemplo usando GCC):
    ```bash
    gcc mochila.c -o mochila
    ```

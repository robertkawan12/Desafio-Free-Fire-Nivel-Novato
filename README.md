# 🏗️ Sistema de Montagem da Torre de Fuga

Este projeto implementa um **sistema de priorização e montagem de componentes** para a fase final de um jogo, em que o jogador precisa montar uma torre de resgate com os componentes certos, na ordem correta e com a prioridade adequada.

---

## 🚀 Funcionalidades

-   **Cadastro de componentes**

    -   Até 20 componentes
    -   Cada componente possui:
        -   Nome (ex: "chip central")
        -   Tipo (ex: "controle", "suporte", "propulsão")
        -   Prioridade (1 a 10)

-   **Ordenação**

    -   **Bubble Sort** → ordenar por nome (string)
    -   **Insertion Sort** → ordenar por tipo (string)
    -   **Selection Sort** → ordenar por prioridade (int)
    -   Cada algoritmo exibe **número de comparações** e **tempo de execução**

-   **Busca binária**

    -   Apenas após ordenação por nome
    -   Localiza componente-chave necessário para iniciar a montagem da torre
    -   Exibe número de comparações realizadas

-   **Exibição de componentes**
    -   Formata e mostra todos os componentes cadastrados
    -   Confirma visualmente a presença do componente-chave

---

## 📊 Comparação de algoritmos

-   **Bubble Sort (nome)** → simples, comparações baseadas em strings
-   **Insertion Sort (tipo)** → eficiente para listas quase ordenadas
-   **Selection Sort (prioridade)** → fácil de implementar, mas não é estável
-   **Busca binária** → muito rápida em vetor ordenado, reduz número de comparações em relação à busca sequencial

---

## 🖥️ Como executar

1. Compile o código:

```bash
gcc torre_fuga.c -o torre_fuga
```

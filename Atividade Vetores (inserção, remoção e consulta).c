#include <stdio.h>

#define MAX 50

void imprimir(int v[], int n) {
    if (n == 0) {
        printf("Vetor vazio!\n");
        return;
    }
    printf("Vetor: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", v[i]);
    }
    printf("\n");
}

int buscaBinaria(int v[], int n, int x) {
    int inicio = 0, fim = n - 1, meio;
    while (inicio <= fim) {
        meio = (inicio + fim) / 2;
        if (v[meio] == x) return meio;
        if (v[meio] < x) inicio = meio + 1;
        else fim = meio - 1;
    }
    return -1;
}

int inserirOrdenado(int v[], int *n, int valor) {
    if (*n >= MAX) return 0;

    int i = *n - 1;
    while (i >= 0 && v[i] > valor) {
        v[i + 1] = v[i];
        i--;
    }
    v[i + 1] = valor;
    (*n)++;
    return 1;
}

int removerElemento(int v[], int *n, int valor) {
    int pos = buscaBinaria(v, *n, valor);
    if (pos == -1) return 0;

    for (int i = pos; i < *n - 1; i++) {
        v[i] = v[i + 1];
    }
    (*n)--;
    return 1;
}

int main() {
    int vetor[MAX];
    int tamanho, qtd, valor;
    int opcao;

    do {
        printf("Digite o tamanho do vetor (3 a 50): ");
        scanf("%d", &tamanho);
    } while (tamanho < 3 || tamanho > 50);

    int n = 0;

    printf("Digite %d valores inteiros:\n", tamanho);
    for (int i = 0; i < tamanho; i++) {
        scanf("%d", &valor);
        inserirOrdenado(vetor, &n, valor);
    }

    do {
        printf("\n--- MENU ---\n");
        printf("1 - Imprimir vetor\n");
        printf("2 - Consultar elemento\n");
        printf("3 - Remover elemento\n");
        printf("4 - Inserir elemento\n");
        printf("5 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                imprimir(vetor, n);
                break;
            case 2:
                printf("Digite o valor a ser consultado: ");
                scanf("%d", &valor);
                int pos;
                pos = buscaBinaria(vetor, n, valor);
                if (pos == -1) printf("Elemento nao encontrado.\n");
                else printf("Elemento encontrado na posicao %d.\n", pos);
                break;
            case 3:
                printf("Digite o valor a ser removido: ");
                scanf("%d", &valor);
                if (removerElemento(vetor, &n, valor))
                    printf("Elemento removido com sucesso.\n");
                else
                    printf("Elemento nao encontrado.\n");
                break;
            case 4:
                printf("Digite o valor a ser inserido: ");
                scanf("%d", &valor);
                if (inserirOrdenado(vetor, &n, valor))
                    printf("Elemento inserido com sucesso.\n");
                else
                    printf("Vetor cheio! Nao foi possivel inserir.\n");
                break;
            case 5:
                printf("Encerrando programa...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 5);

    return 0;
}

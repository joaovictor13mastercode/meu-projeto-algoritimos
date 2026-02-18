#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long comparacoes = 0;
long long movimentacoes = 0;

// Bubble Sort 
void bubbleSort(int arr[], int n) {
    comparacoes = 0;
    movimentacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparacoes++; 
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                movimentacoes++; 
            }
        }
    }
}

// Selection Sort 
void selectionSort(int arr[], int n) {
    comparacoes = 0;
    movimentacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            comparacoes++; // comparou para ver qual era menor
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int temp = arr[minIndex];
            arr[minIndex] = arr[i];
            arr[i] = temp;
            movimentacoes++; //Ele só troca quando tem certeza
        }
    }
}

// Função para criar a fila bagunçada (do maior para o menor)
void prepararVetor(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = n - i; // Ex: se n=100, o primeiro é 100, depois 99...
    }
}

void realizarTeste(int n, const char* nomeAlgoritmo) {
    int *vetor = (int *)malloc(n * sizeof(int));
    prepararVetor(vetor, n);

    clock_t inicio, fim;
    double tempo_ms;

    inicio = clock(); // Liga o cronômetro
    
    if (nomeAlgoritmo == "Bubble Sort") {
        bubbleSort(vetor, n);
    } else {
        selectionSort(vetor, n);
    }
    
    fim = clock(); // Para o cronômetro
    tempo_ms = (double)(fim - inicio) * 1000 / CLOCKS_PER_SEC;

    printf("%-15s | %-7d | %-10.2f | %-12lld | %-12lld\n", 
           nomeAlgoritmo, n, tempo_ms, comparacoes, movimentacoes);

    free(vetor); 
}

int main() {
    int tamanhos[] = {100, 1000, 10000};

    printf("Algoritmo       | Tamanho | Tempo (ms) | Comparacoes  | Movimentacoes\n");
    printf("----------------------------------------------------------------------\n");

    // Testando o Bubble Sort
    for (int i = 0; i < 3; i++) {
        realizarTeste(tamanhos[i], "Bubble Sort");
    }

    // Testando o Selection Sort
    for (int i = 0; i < 3; i++) {
        realizarTeste(tamanhos[i], "Selection Sort");
    }

    return 0;
}
#ifndef ORDENACAO_H
#define ORDENACAO_H

// Estrutura para contabilizar as métricas do algoritmo
typedef struct {
    unsigned long long comparacoes;
    unsigned long long trocas;
    double tempo_segundos;
} Metricas;

void bubbleSort(int *vetor, int n, Metricas *m);
void insertionSort(int *vetor, int n, Metricas *m);
void selectionSort(int *vetor, int n, Metricas *m);
void shellSort(int *vetor, int n, Metricas *m);
void quickSort(int *vetor, int n, Metricas *m);
void heapSort(int *vetor, int n, Metricas *m);

void gerarVetorAleatorio(int *v, int n);
void gerarVetorOrdenado(int *v, int n);
void gerarVetorInverso(int *v, int n);
void gerarVetorQuaseOrdenado(int *v, int n, double fracao);

#endif

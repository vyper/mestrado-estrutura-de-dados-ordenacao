#include <stdlib.h>

#include "ordenacao.h"

static void trocar(int *a, int *b, Metricas *m)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
    m->trocas++;
}

void bubbleSort(int *vetor, int n, Metricas *m)
{
    m->comparacoes = 0;
    m->trocas = 0;

    int limite = n - 1;

    while (limite > 0) {
        int ultima_troca = 0;

        for (int i = 0; i < limite; i++) {
            m->comparacoes++;
            if (vetor[i] > vetor[i + 1]) {
                trocar(&vetor[i], &vetor[i + 1], m);
                ultima_troca = i;
            }
        }

        limite = ultima_troca;
    }
}

void insertionSort(int *vetor, int n, Metricas *m)
{
    m->comparacoes = 0;
    m->trocas = 0;

    for (int i = 1; i < n; i++) {
        int chave = vetor[i];
        int j = i - 1;

        while (j >= 0) {
            m->comparacoes++;
            if (vetor[j] > chave) {
                vetor[j + 1] = vetor[j];
                m->trocas++;
                j--;
            } else {
                break;
            }
        }

        vetor[j + 1] = chave;
    }
}

void selectionSort(int *vetor, int n, Metricas *m)
{
    m->comparacoes = 0;
    m->trocas = 0;

    for (int i = 0; i < n - 1; i++) {
        int min = i;

        for (int j = i + 1; j < n; j++) {
            m->comparacoes++;
            if (vetor[j] < vetor[min]) {
                min = j;
            }
        }

        if (min != i) {
            trocar(&vetor[i], &vetor[min], m);
        }
    }
}

void shellSort(int *vetor, int n, Metricas *m)
{
    m->comparacoes = 0;
    m->trocas = 0;

    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int chave = vetor[i];
            int j = i - gap;

            while (j >= 0) {
                m->comparacoes++;
                if (vetor[j] > chave) {
                    vetor[j + gap] = vetor[j];
                    m->trocas++;
                    j -= gap;
                } else {
                    break;
                }
            }

            vetor[j + gap] = chave;
        }
    }
}

static int particionar(int *vetor, int inicio, int fim, Metricas *m)
{
    int pivo = vetor[fim];
    int i = inicio - 1;

    for (int j = inicio; j < fim; j++) {
        m->comparacoes++;
        if (vetor[j] <= pivo) {
            i++;
            if (i != j) {
                trocar(&vetor[i], &vetor[j], m);
            }
        }
    }

    if (i + 1 != fim) {
        trocar(&vetor[i + 1], &vetor[fim], m);
    }

    return i + 1;
}

static void quickSortRecursivo(int *vetor, int inicio, int fim, Metricas *m)
{
    if (inicio >= fim) {
        return;
    }

    int p = particionar(vetor, inicio, fim, m);
    quickSortRecursivo(vetor, inicio, p - 1, m);
    quickSortRecursivo(vetor, p + 1, fim, m);
}

void quickSort(int *vetor, int n, Metricas *m)
{
    m->comparacoes = 0;
    m->trocas = 0;

    quickSortRecursivo(vetor, 0, n - 1, m);
}

static void peneirar(int *vetor, int n, int raiz, Metricas *m)
{
    while (1) {
        int maior = raiz;
        int esq = 2 * raiz + 1;
        int dir = 2 * raiz + 2;

        if (esq < n) {
            m->comparacoes++;
            if (vetor[esq] > vetor[maior]) {
                maior = esq;
            }
        }

        if (dir < n) {
            m->comparacoes++;
            if (vetor[dir] > vetor[maior]) {
                maior = dir;
            }
        }

        if (maior == raiz) {
            break;
        }

        trocar(&vetor[raiz], &vetor[maior], m);
        raiz = maior;
    }
}

void heapSort(int *vetor, int n, Metricas *m)
{
    m->comparacoes = 0;
    m->trocas = 0;

    for (int i = n / 2 - 1; i >= 0; i--) {
        peneirar(vetor, n, i, m);
    }

    for (int i = n - 1; i > 0; i--) {
        trocar(&vetor[0], &vetor[i], m);
        peneirar(vetor, i, 0, m);
    }
}

void gerarVetorAleatorio(int *v, int n)
{
    for (int i = 0; i < n; i++) v[i] = rand() % 100000;
}

void gerarVetorOrdenado(int *v, int n)
{
    for (int i = 0; i < n; i++) v[i] = i;
}

void gerarVetorInverso(int *v, int n)
{
    for (int i = 0; i < n; i++) v[i] = n - i;
}

void gerarVetorQuaseOrdenado(int *v, int n, double fracao)
{
    gerarVetorOrdenado(v, n);

    int num_trocas = (int)(n * fracao);

    for (int k = 0; k < num_trocas; k++) {
        int i = rand() % (n - 1);
        int tmp = v[i];
        v[i] = v[i + 1];
        v[i + 1] = tmp;
    }
}

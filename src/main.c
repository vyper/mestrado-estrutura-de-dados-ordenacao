#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ordenacao.h"

typedef void (*Algoritmo)(int *, int, Metricas *);

// Medição de tempo de CPU de alta resolução
static void medir(Algoritmo alg, int *vetor, int n, Metricas *m)
{
    struct timespec inicio, fim;

    clock_gettime(CLOCK_MONOTONIC, &inicio);
    alg(vetor, n, m);
    clock_gettime(CLOCK_MONOTONIC, &fim);

    m->tempo_segundos = (fim.tv_sec - inicio.tv_sec) +
                        (fim.tv_nsec - inicio.tv_nsec) / 1e9;
}

static FILE *abrir_csv(const char *caminho, const char *cabecalho)
{
    FILE *f = fopen(caminho, "w");
    if (f == NULL) {
        fprintf(stderr, "Erro ao criar %s (a pasta data/ existe?)\n", caminho);
        exit(1);
    }
    fprintf(f, "%s\n", cabecalho);
    return f;
}

static int esta_ordenado(int *v, int n)
{
    for (int i = 1; i < n; i++) {
        if (v[i - 1] > v[i]) return 0;
    }
    return 1;
}

static void problema1(void)
{
    const int N = 30000;
    const char *algoritmos[] = { "bubblesort", "insertionsort", "selectionsort" };
    Algoritmo funcoes[] = { bubbleSort, insertionSort, selectionSort };
    const char *cenarios[] = { "aleatorio", "ordenado", "inverso" };

    int *base = malloc(N * sizeof(int));
    int *vetor = malloc(N * sizeof(int));
    if (base == NULL || vetor == NULL) exit(1);

    FILE *csv = abrir_csv("data/problema1.csv",
                          "algoritmo,cenario,tempo_segundos,comparacoes,trocas");

    printf("=== Problema 1: O Custo de Operacoes Teoricas vs. Tempo Real (N=%d) ===\n\n", N);
    printf("%-15s %-10s %14s %18s %18s\n",
           "Algoritmo", "Cenario", "Tempo (s)", "Comparacoes", "Trocas");

    for (int c = 0; c < 3; c++) {
        srand(42); // Semente fixa para garantir que todos testem os mesmos dados
        if (c == 0) gerarVetorAleatorio(base, N);
        if (c == 1) gerarVetorOrdenado(base, N);
        if (c == 2) gerarVetorInverso(base, N);

        for (int a = 0; a < 3; a++) {
            Metricas m;
            memcpy(vetor, base, N * sizeof(int));
            medir(funcoes[a], vetor, N, &m);

            if (!esta_ordenado(vetor, N)) {
                fprintf(stderr, "ERRO: %s nao ordenou o vetor!\n", algoritmos[a]);
                exit(1);
            }

            printf("%-15s %-10s %14.6f %18llu %18llu\n",
                   algoritmos[a], cenarios[c], m.tempo_segundos,
                   m.comparacoes, m.trocas);
            fprintf(csv, "%s,%s,%.6f,%llu,%llu\n",
                    algoritmos[a], cenarios[c], m.tempo_segundos,
                    m.comparacoes, m.trocas);
        }
    }

    fclose(csv);
    free(base);
    free(vetor);
    printf("\nDados gravados em data/problema1.csv\n\n");
}

static void problema2(void)
{
    const int N = 5000;
    const int EXECUCOES = 10;
    const char *algoritmos[] = { "heapsort", "quicksort" };
    Algoritmo funcoes[] = { heapSort, quickSort };

    int *vetor = malloc(N * sizeof(int));
    if (vetor == NULL) exit(1);

    FILE *csv = abrir_csv("data/problema2.csv",
                          "algoritmo,execucao,tempo_segundos,comparacoes,trocas");

    printf("=== Problema 2: O Desafio do Quicksort Classico (N=%d, vetor ordenado, %d execucoes) ===\n\n",
           N, EXECUCOES);

    for (int a = 0; a < 2; a++) {
        double tempos[EXECUCOES];
        Metricas m;

        for (int e = 0; e < EXECUCOES; e++) {
            gerarVetorOrdenado(vetor, N);
            medir(funcoes[a], vetor, N, &m);

            if (!esta_ordenado(vetor, N)) {
                fprintf(stderr, "ERRO: %s nao ordenou o vetor!\n", algoritmos[a]);
                exit(1);
            }

            tempos[e] = m.tempo_segundos;
            fprintf(csv, "%s,%d,%.9f,%llu,%llu\n",
                    algoritmos[a], e + 1, m.tempo_segundos,
                    m.comparacoes, m.trocas);
        }

        double soma = 0.0;
        for (int e = 0; e < EXECUCOES; e++) soma += tempos[e];
        double media = soma / EXECUCOES;

        double soma_quad = 0.0;
        for (int e = 0; e < EXECUCOES; e++) {
            soma_quad += (tempos[e] - media) * (tempos[e] - media);
        }
        double desvio = sqrt(soma_quad / (EXECUCOES - 1));

        printf("%-10s tempo medio: %.9f s | desvio padrao: %.9f s | "
               "comparacoes: %llu | trocas: %llu\n",
               algoritmos[a], media, desvio, m.comparacoes, m.trocas);
    }

    fclose(csv);
    free(vetor);
    printf("\nDados gravados em data/problema2.csv\n\n");
}

static void problema3(void)
{
    const int N = 50000;
    const char *algoritmos[] = { "insertionsort", "shellsort" };
    Algoritmo funcoes[] = { insertionSort, shellSort };

    int *base = malloc(N * sizeof(int));
    int *vetor = malloc(N * sizeof(int));
    if (base == NULL || vetor == NULL) exit(1);

    srand(42); // Semente fixa para garantir que todos testem os mesmos dados
    gerarVetorQuaseOrdenado(base, N, 0.005);

    FILE *csv = abrir_csv("data/problema3.csv",
                          "algoritmo,tempo_segundos,comparacoes,trocas");

    printf("=== Problema 3: Dados Quase-Ordenados e o Shellsort (N=%d, 0,5%% trocado) ===\n\n", N);
    printf("%-15s %14s %18s %18s\n", "Algoritmo", "Tempo (s)", "Comparacoes", "Trocas");

    for (int a = 0; a < 2; a++) {
        Metricas m;
        memcpy(vetor, base, N * sizeof(int));
        medir(funcoes[a], vetor, N, &m);

        if (!esta_ordenado(vetor, N)) {
            fprintf(stderr, "ERRO: %s nao ordenou o vetor!\n", algoritmos[a]);
            exit(1);
        }

        printf("%-15s %14.6f %18llu %18llu\n",
               algoritmos[a], m.tempo_segundos, m.comparacoes, m.trocas);
        fprintf(csv, "%s,%.6f,%llu,%llu\n",
                algoritmos[a], m.tempo_segundos, m.comparacoes, m.trocas);
    }

    fclose(csv);
    free(base);
    free(vetor);
    printf("\nDados gravados em data/problema3.csv\n");
}

int main(int argc, char *argv[])
{
    int qual = 0;
    if (argc > 1) qual = atoi(argv[1]);

    if (qual == 0 || qual == 1) problema1();
    if (qual == 0 || qual == 2) problema2();
    if (qual == 0 || qual == 3) problema3();

    return 0;
}

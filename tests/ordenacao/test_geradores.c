#include <stdlib.h>

#include "unity.h"
#include "ordenacao.h"

#define N 1000

int v[N];

void setUp(void) {}

void tearDown(void) {}

void test_aleatorio_e_reprodutivel_com_seed_fixa(void)
{
    int v2[N];

    srand(42);
    gerarVetorAleatorio(v, N);
    srand(42);
    gerarVetorAleatorio(v2, N);

    TEST_ASSERT_EQUAL_INT_ARRAY(v, v2, N);
}

void test_aleatorio_fica_na_faixa_esperada(void)
{
    srand(42);
    gerarVetorAleatorio(v, N);

    for (int i = 0; i < N; i++) {
        TEST_ASSERT_TRUE(v[i] >= 0 && v[i] < 100000);
    }
}

void test_ordenado_e_crescente(void)
{
    gerarVetorOrdenado(v, N);

    for (int i = 0; i < N; i++) {
        TEST_ASSERT_EQUAL_INT(i, v[i]);
    }
}

void test_inverso_e_estritamente_decrescente(void)
{
    gerarVetorInverso(v, N);

    TEST_ASSERT_EQUAL_INT(N, v[0]);
    TEST_ASSERT_EQUAL_INT(1, v[N - 1]);
    for (int i = 1; i < N; i++) {
        TEST_ASSERT_TRUE(v[i - 1] > v[i]);
    }
}

void test_quase_ordenado_e_uma_permutacao(void)
{
    int visto[N] = { 0 };

    srand(42);
    gerarVetorQuaseOrdenado(v, N, 0.005);

    for (int i = 0; i < N; i++) {
        TEST_ASSERT_TRUE(v[i] >= 0 && v[i] < N);
        visto[v[i]]++;
    }
    for (int i = 0; i < N; i++) {
        TEST_ASSERT_EQUAL_INT(1, visto[i]);
    }
}

void test_quase_ordenado_difere_pouco_do_ordenado(void)
{
    srand(42);
    gerarVetorQuaseOrdenado(v, N, 0.005);

    int diferentes = 0;
    for (int i = 0; i < N; i++) {
        if (v[i] != i) diferentes++;
    }

    TEST_ASSERT_TRUE(diferentes > 0);
    TEST_ASSERT_TRUE(diferentes <= 10);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_aleatorio_e_reprodutivel_com_seed_fixa);
    RUN_TEST(test_aleatorio_fica_na_faixa_esperada);
    RUN_TEST(test_ordenado_e_crescente);
    RUN_TEST(test_inverso_e_estritamente_decrescente);
    RUN_TEST(test_quase_ordenado_e_uma_permutacao);
    RUN_TEST(test_quase_ordenado_difere_pouco_do_ordenado);

    return UNITY_END();
}

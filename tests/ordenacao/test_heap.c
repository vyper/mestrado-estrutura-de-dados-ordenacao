#include "unity.h"
#include "ordenacao.h"

Metricas m;

void setUp(void)
{
    m.comparacoes = 999;
    m.trocas = 999;
}

void tearDown(void) {}

void test_ordena_vetor_aleatorio(void)
{
    int vetor[] = { 5, 2, 9, 1, 7, 3 };
    int esperado[] = { 1, 2, 3, 5, 7, 9 };

    heapSort(vetor, 6, &m);

    TEST_ASSERT_EQUAL_INT_ARRAY(esperado, vetor, 6);
}

void test_ordena_vetor_com_duplicatas(void)
{
    int vetor[] = { 4, 1, 4, 2, 1 };
    int esperado[] = { 1, 1, 2, 4, 4 };

    heapSort(vetor, 5, &m);

    TEST_ASSERT_EQUAL_INT_ARRAY(esperado, vetor, 5);
}

void test_ordena_vetor_ordenado(void)
{
    int vetor[] = { 1, 2, 3, 4, 5, 6 };
    int esperado[] = { 1, 2, 3, 4, 5, 6 };

    heapSort(vetor, 6, &m);

    TEST_ASSERT_EQUAL_INT_ARRAY(esperado, vetor, 6);
    TEST_ASSERT_TRUE(m.comparacoes > 0);
}

void test_ordena_vetor_inverso(void)
{
    int vetor[] = { 6, 5, 4, 3, 2, 1 };
    int esperado[] = { 1, 2, 3, 4, 5, 6 };

    heapSort(vetor, 6, &m);

    TEST_ASSERT_EQUAL_INT_ARRAY(esperado, vetor, 6);
}

void test_um_elemento(void)
{
    int vetor[] = { 42 };

    heapSort(vetor, 1, &m);

    TEST_ASSERT_EQUAL_INT(42, vetor[0]);
    TEST_ASSERT_EQUAL_UINT64(0, m.comparacoes);
    TEST_ASSERT_EQUAL_UINT64(0, m.trocas);
}

void test_vetor_vazio(void)
{
    int vetor[] = { 0 };

    heapSort(vetor, 0, &m);

    TEST_ASSERT_EQUAL_UINT64(0, m.comparacoes);
    TEST_ASSERT_EQUAL_UINT64(0, m.trocas);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_ordena_vetor_aleatorio);
    RUN_TEST(test_ordena_vetor_com_duplicatas);
    RUN_TEST(test_ordena_vetor_ordenado);
    RUN_TEST(test_ordena_vetor_inverso);
    RUN_TEST(test_um_elemento);
    RUN_TEST(test_vetor_vazio);

    return UNITY_END();
}

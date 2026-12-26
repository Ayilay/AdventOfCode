#include "unity.h"
#include "util.h"

void setUp(void) {
}

void tearDown(void) {
}

void test_intpow10(void)
{
    TEST_ASSERT_EQUAL( 1,     intpow10(0) );
    TEST_ASSERT_EQUAL( 10,    intpow10(1) );
    TEST_ASSERT_EQUAL( 100,   intpow10(2) );
    TEST_ASSERT_EQUAL( 1000,  intpow10(3) );
    TEST_ASSERT_EQUAL( 10000, intpow10(4) );
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_intpow10);

    return UNITY_END();
}


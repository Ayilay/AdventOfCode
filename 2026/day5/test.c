#include "day_helpers.h"
#include "util.h"

#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

// TODO: put this in unit tests for util.h
void test_digit(void)
{

    TEST_ASSERT_EQUAL( 5, digit(5, 0) );
    TEST_ASSERT_EQUAL( 0, digit(5, 1) );

    for( int i = 0; i <= 9; i++ )
    {
        int result = digit( 9876543210, i );
        if( i != result ){
            printf("expected %d, was %d\n", i, result );
            TEST_FAIL();
        }
    }
}

// TODO: put this in unit tests for util.h
void test_intpow10(void)
{
    TEST_ASSERT_EQUAL( 1,     intpow10(0) );
    TEST_ASSERT_EQUAL( 10,    intpow10(1) );
    TEST_ASSERT_EQUAL( 100,   intpow10(2) );
    TEST_ASSERT_EQUAL( 1000,  intpow10(3) );
    TEST_ASSERT_EQUAL( 10000, intpow10(4) );
}

void test_replace(void)
{
    int num;

    TEST_ASSERT_EQUAL( 2, replace(0, 0, 2));

    num = 1;
    TEST_ASSERT_EQUAL( 2, replace(num, 1, 2));
    TEST_ASSERT_EQUAL( 9, replace(num, 1, 9));
    TEST_ASSERT_EQUAL( 1, replace(num, 5, 2));
    TEST_ASSERT_EQUAL( 0, replace(num, 1, 0));

    num = 1111;
    TEST_ASSERT_EQUAL( num*2, replace(num, 1, 2));
    TEST_ASSERT_EQUAL( num*9, replace(num, 1, 9));
    TEST_ASSERT_EQUAL( num,   replace(num, 2, 1));
    TEST_ASSERT_EQUAL( 0,     replace(num, 1, 0));

    TEST_ASSERT_EQUAL( 808, replace(108, 1, 8));

    TEST_ASSERT_EQUAL( 8, replace(0, 0, 8));
}

void test_octal(void)
{
    TEST_ASSERT_EQUAL( 0, toOctal(0));
    TEST_ASSERT_EQUAL( 1, toOctal(1));
    TEST_ASSERT_EQUAL( 7, toOctal(7));
    TEST_ASSERT_EQUAL( 10, toOctal(8));

    TEST_ASSERT_EQUAL( 173, toOctal(123));
    TEST_ASSERT_EQUAL( 255, toOctal(173));
}


int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_replace);
    RUN_TEST(test_digit);
    RUN_TEST(test_intpow10);
    RUN_TEST(test_octal);

    return UNITY_END();
}

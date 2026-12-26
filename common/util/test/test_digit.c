#include "unity.h"
#include "util.h"

void setUp(void) {
}

void tearDown(void) {
}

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

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_digit);

    return UNITY_END();
}

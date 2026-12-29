#include "day_helpers.h"
#include "util.h"

#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_to_coord(void)
{
    Coord c;

    c = to_coord("10606,13707");
    TEST_ASSERT_EQUAL( c.x, 10606 );
    TEST_ASSERT_EQUAL( c.y, 13707 );

    c = to_coord("+17,-161");
    TEST_ASSERT_EQUAL( c.x, 17 );
    TEST_ASSERT_EQUAL( c.y, -161 );

    c = to_coord("-91,+60");
    TEST_ASSERT_EQUAL( c.x, -91 );
    TEST_ASSERT_EQUAL( c.y, 60 );
}

void test_is_coord(void)
{
    TEST_ASSERT_TRUE( is_coord("-123,567") );
    TEST_ASSERT_TRUE( is_coord("+1,1") );
    TEST_ASSERT_TRUE( is_coord("5,+9") );
    TEST_ASSERT_FALSE( is_coord("ABCD") );
}


int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_to_coord);
    RUN_TEST(test_is_coord);

    return UNITY_END();
}

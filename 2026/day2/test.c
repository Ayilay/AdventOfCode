#include "day_helpers.h"
#include "util.h"
#include "string.h"

#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_arithmetic(void)
{
    TEST_ASSERT_EQUAL_INT(2, 1 + 1);
    TEST_ASSERT_EQUAL_INT(3, 10 / 3);
}

void test_strings(void)
{
    TEST_ASSERT_EQUAL_STRING("abc", "abc");
    TEST_ASSERT_EQUAL_size_t(5, strlen("hello"));
}

void test_dist_to_next(void)
{
    TEST_ASSERT_EQUAL( dist_to_next('r', 'o'), 1 );
    TEST_ASSERT_EQUAL( dist_to_next('r', 'y'), 2 );
    TEST_ASSERT_EQUAL( dist_to_next('r', 'g'), 3 );
    TEST_ASSERT_EQUAL( dist_to_next('r', 'b'), 4 );
    TEST_ASSERT_EQUAL( dist_to_next('r', 'v'), 5 );
    TEST_ASSERT_EQUAL( dist_to_next('r', 'r'), 6 );

    TEST_ASSERT_EQUAL( dist_to_next('v', 'r'), 1 );
    TEST_ASSERT_EQUAL( dist_to_next('v', 'o'), 2 );
    TEST_ASSERT_EQUAL( dist_to_next('v', 'y'), 3 );
    TEST_ASSERT_EQUAL( dist_to_next('v', 'g'), 4 );
    TEST_ASSERT_EQUAL( dist_to_next('v', 'b'), 5 );
    TEST_ASSERT_EQUAL( dist_to_next('v', 'v'), 6 );
}

void test_max_dist(void)
{
    TEST_ASSERT_EQUAL( max_dist("rrbbyy"), 32 );
    TEST_ASSERT_EQUAL( max_dist("rybryb"), 32 );

    TEST_ASSERT_EQUAL( max_dist("rvvvbg"), 33 );
    TEST_ASSERT_EQUAL( max_dist("vrvbvg"), 33 );
}

void test_more_waypoints(void)
{
    int freqs[255] = { 0 };
    TEST_ASSERT_FALSE( more_waypoints(freqs) );

    freqs['r'] = 1;
    TEST_ASSERT_TRUE( more_waypoints(freqs) );

    memset(freqs, 0, sizeof(freqs));
    TEST_ASSERT_FALSE( more_waypoints(freqs) );

    freqs['v'] = 1;
    TEST_ASSERT_TRUE( more_waypoints(freqs) );
    
}

void test_next_max(void)
{
    int freqs[255] = { 0 };
    memset(freqs, 0, sizeof(freqs));

    // Case: Only 1 waypoint left (r). Next max is always 'r' regardless of current
    freqs['r'] = 1;
    TEST_ASSERT_EQUAL( 'r', next_max(freqs, 'r') );
    TEST_ASSERT_EQUAL( 'r', next_max(freqs, 'o') );
    TEST_ASSERT_EQUAL( 'r', next_max(freqs, 'y') );
    TEST_ASSERT_EQUAL( 'r', next_max(freqs, 'g') );
    TEST_ASSERT_EQUAL( 'r', next_max(freqs, 'b') );
    TEST_ASSERT_EQUAL( 'r', next_max(freqs, 'v') );

    // Next max is always self if it exists at least once
    memset(freqs, 0, sizeof(freqs));
    freqs['r'] = 1;
    freqs['o'] = 1;
    freqs['y'] = 1;
    freqs['g'] = 1;
    freqs['b'] = 1;
    freqs['v'] = 1;
    TEST_ASSERT_EQUAL( 'r', next_max(freqs, 'r') );
    TEST_ASSERT_EQUAL( 'o', next_max(freqs, 'o') );
    TEST_ASSERT_EQUAL( 'y', next_max(freqs, 'y') );
    TEST_ASSERT_EQUAL( 'g', next_max(freqs, 'g') );
    TEST_ASSERT_EQUAL( 'b', next_max(freqs, 'b') );
    TEST_ASSERT_EQUAL( 'v', next_max(freqs, 'v') );

    // No more 'r' -> max dist is the 'latest' available color
    memset(freqs, 0, sizeof(freqs));
    freqs['o'] = 1;
    freqs['y'] = 1;
    freqs['g'] = 1;
    freqs['b'] = 1;
    freqs['v'] = 1;
    TEST_ASSERT_EQUAL( 'v', next_max(freqs, 'r') );
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_arithmetic);
    RUN_TEST(test_strings);
    RUN_TEST(test_dist_to_next);

    RUN_TEST(test_more_waypoints);
    RUN_TEST(test_next_max);
    RUN_TEST(test_max_dist);
    return UNITY_END();
}

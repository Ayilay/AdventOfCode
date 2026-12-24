#include "day_helpers.h"
#include "util.h"

#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

// Deprecated function, not useful
void test_streq_wild(void)
{
    // Trivial cases
    TEST_ASSERT_TRUE( streq_wild( "", "", 0) );
    TEST_ASSERT_TRUE( streq_wild( "a", "a", 0) );
    TEST_ASSERT_TRUE( streq_wild( "", "", 1) );

    TEST_ASSERT_TRUE( streq_wild( "abc", "abc", 1 ));
    TEST_ASSERT_TRUE( streq_wild( "abc", "abc", 2 ));
    TEST_ASSERT_TRUE( streq_wild( "abc", "abc", 3 ));
    TEST_ASSERT_TRUE( streq_wild( "abc", "abc", 4 ));

    TEST_ASSERT_TRUE( streq_wild( "rgbrbgrgb", "rgb", 3 ));
    TEST_ASSERT_TRUE( streq_wild( "rgbrbgrgb", "r?b", 3 ));
    TEST_ASSERT_TRUE( streq_wild( "rgbrbgrgb", "???", 3 ));
    TEST_ASSERT_FALSE( streq_wild( "rgbrbgrgb", "sss", 3 ));
}

void test_seq_possible(void)
{
    TEST_ASSERT_TRUE( seq_possible( "rrr", "r", 1 ));
    TEST_ASSERT_FALSE( seq_possible( "rrb", "r", 1 ));

    TEST_ASSERT_TRUE( seq_possible( "rgbrgbrgb", "rgb", 3 ));

    // This is how the solver loop should iterate over the input
    TEST_ASSERT_FALSE( seq_possible("rgbrgbrgbr", "r", 1 ));
    TEST_ASSERT_FALSE( seq_possible("rgbrgbrgbr", "rg", 2 ));
    TEST_ASSERT_TRUE(  seq_possible("rgbrgbrgbr", "rgb", 3 ));

    TEST_ASSERT_FALSE( seq_possible( "?rv", "?", 1 ) );
    TEST_ASSERT_TRUE( seq_possible( "?rv", "?r", 2 ) );

    TEST_ASSERT_FALSE( seq_possible("o??v???y", "o", 1) );
    TEST_ASSERT_FALSE( seq_possible("o??v???y", "o?", 2) );
    TEST_ASSERT_FALSE( seq_possible("o??v???y", "o??", 3) );
    TEST_ASSERT_FALSE( seq_possible("o??v???y", "o??v", 4) );
    TEST_ASSERT_TRUE(  seq_possible("o??v???y", "o??v?", 5) );

    TEST_ASSERT_FALSE( seq_possible("??bg?v??", "?", 1) );
    TEST_ASSERT_FALSE( seq_possible("??bg?v??", "??", 2) );
    TEST_ASSERT_FALSE( seq_possible("??bg?v??", "??b", 3) );
    TEST_ASSERT_TRUE( seq_possible("??bg?v??", "??bg", 4) );

    TEST_ASSERT_TRUE( seq_possible("??b?????", "?", 1));

    TEST_ASSERT_TRUE( seq_possible("???", "?", 1));

    TEST_ASSERT_FALSE( seq_possible("gyv?r", "g", 1));
    TEST_ASSERT_FALSE( seq_possible("gyv?r", "gy", 2));
    TEST_ASSERT_FALSE( seq_possible("gyv?r", "gyv", 3));
    TEST_ASSERT_FALSE( seq_possible("gyv?r", "gyv?", 4));
    TEST_ASSERT_TRUE( seq_possible("gyv?r", "gyv?r", 5));

    // worst-case
    TEST_ASSERT_FALSE( seq_possible("abc", "a", 1));
    TEST_ASSERT_FALSE( seq_possible("abc", "ab", 2));
    TEST_ASSERT_TRUE(  seq_possible("abc", "abc", 3));
}


int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_streq_wild);
    RUN_TEST(test_seq_possible);

    return UNITY_END();
}

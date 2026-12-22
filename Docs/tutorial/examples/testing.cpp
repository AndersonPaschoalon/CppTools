// Tutorial: testing (Unity, through cpptools_unity.h).
#include <string>

#include "cpptools.h"
#include "cpptools_unity.h"  // test code only: see the tutorial

// Unity calls setUp() before and tearDown() after every test.
static CsvParser* parser = nullptr;

void setUp(void)
{
    parser = new CsvParser();
    parser->setHeaders({"name", "size"});
}

void tearDown(void)
{
    delete parser;
    parser = nullptr;
}

void test_pos_findsEveryLabel(void)
{
    TEST_ASSERT_EQUAL_UINT64(0, parser->pos("name"));
    TEST_ASSERT_EQUAL_UINT64(1, parser->pos("size"));
}

void test_pos_unknownLabel_returnsNotFound(void)
{
    TEST_ASSERT_TRUE(parser->pos("missing") == CsvParser::NOT_FOUND);
}

void test_trimCopy_removesSpacesAtBothEnds(void)
{
    TEST_ASSERT_EQUAL_STRING("abc", StringUtils::trimCopy("  abc ").c_str());
}

void test_toCsv_formatsDoubles(void)
{
    std::vector<double> v = {0.5, 2};
    TEST_ASSERT_EQUAL_STRING("0.5,2", VectorUtils::toCsv(v).c_str());
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.5f, (float)v[0]);  // DOUBLE asserts are disabled in this Unity build
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_pos_findsEveryLabel);
    RUN_TEST(test_pos_unknownLabel_returnsNotFound);
    RUN_TEST(test_trimCopy_removesSpacesAtBothEnds);
    RUN_TEST(test_toCsv_formatsDoubles);
    return UNITY_END();  // exit code = number of failed tests
}

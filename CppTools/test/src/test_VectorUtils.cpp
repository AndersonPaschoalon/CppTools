#include <string>
#include <vector>

#include "test_helpers.h"
#include "utils/VectorUtils.h"

typedef std::vector<std::string> StrVec;

void setUp(void) {}
void tearDown(void) {}

//
// removeDuplicates (keeps original order)
//

void test_removeDuplicates_keepsFirstOccurrenceInOriginalOrder(void)
{
    StrVec input = {"b", "a", "b", "c", "a"};

    StrVec result = VectorUtils::removeDuplicates(input);

    ASSERT_STRING_VECTOR((StrVec{"b", "a", "c"}), result);
}

void test_removeDuplicates_noDuplicates_returnsSameSequence(void)
{
    StrVec input = {"z", "y", "x"};

    ASSERT_STRING_VECTOR(input, VectorUtils::removeDuplicates(input));
}

void test_removeDuplicates_emptyVector_returnsEmpty(void)
{
    ASSERT_STRING_VECTOR(StrVec(), VectorUtils::removeDuplicates(StrVec()));
}

void test_removeDuplicates_isCaseSensitive(void)
{
    StrVec input = {"a", "A", "a"};

    ASSERT_STRING_VECTOR((StrVec{"a", "A"}), VectorUtils::removeDuplicates(input));
}

void test_removeDuplicates_doesNotModifyInput(void)
{
    StrVec input = {"b", "a", "b"};
    StrVec copy = input;

    VectorUtils::removeDuplicates(input);

    ASSERT_STRING_VECTOR(copy, input);
}

void test_removeDuplicates_largeInput_keepsOneOfEach(void)
{
    StrVec input;
    for (int i = 0; i < 20000; ++i)
    {
        input.push_back(std::to_string(i % 1000));
    }

    StrVec result = VectorUtils::removeDuplicates(input);

    TEST_ASSERT_EQUAL_UINT64(1000, result.size());
    TEST_ASSERT_EQUAL_STRING("0", result.front().c_str());
    TEST_ASSERT_EQUAL_STRING("999", result.back().c_str());
}

//
// sortAndRemoveDuplicates
//

void test_sortAndRemoveDuplicates_returnsSortedUniqueValues(void)
{
    StrVec input = {"b", "a", "b", "c", "a"};

    ASSERT_STRING_VECTOR((StrVec{"a", "b", "c"}), VectorUtils::sortAndRemoveDuplicates(input));
}

void test_sortAndRemoveDuplicates_emptyVector_returnsEmpty(void)
{
    ASSERT_STRING_VECTOR(StrVec(), VectorUtils::sortAndRemoveDuplicates(StrVec()));
}

//
// toCsv
//

void test_toCsv_strings_joinsWithDefaultComma(void)
{
    StrVec input = {"a", "b", "c"};

    TEST_ASSERT_EQUAL_STRING("a,b,c", VectorUtils::toCsv(input).c_str());
}

void test_toCsv_ints_usesGivenSeparator(void)
{
    std::vector<int> input = {1, 2, 3};

    TEST_ASSERT_EQUAL_STRING("1;2;3", VectorUtils::toCsv(input, ';').c_str());
}

void test_toCsv_singleElement_hasNoSeparator(void)
{
    std::vector<int> input = {42};

    TEST_ASSERT_EQUAL_STRING("42", VectorUtils::toCsv(input).c_str());
}

void test_toCsv_emptyVector_isEmpty(void)
{
    TEST_ASSERT_EQUAL_STRING("", VectorUtils::toCsv(std::vector<double>()).c_str());
}

//
// toVec
//

void test_toVec_splitsOnComma(void)
{
    StrVec values;

    VectorUtils::toVec("Alice,Bob,Charlie,David", values);

    ASSERT_STRING_VECTOR((StrVec{"Alice", "Bob", "Charlie", "David"}), values);
}

void test_toVec_usesGivenSeparator(void)
{
    StrVec values;

    VectorUtils::toVec("1|2|3", values, '|');

    ASSERT_STRING_VECTOR((StrVec{"1", "2", "3"}), values);
}

void test_toVec_keepsEmptyFieldsAndWhitespace(void)
{
    StrVec values;

    VectorUtils::toVec("a,, b,", values);

    ASSERT_STRING_VECTOR((StrVec{"a", "", " b", ""}), values);
}

void test_toVec_emptyString_givesOneEmptyField(void)
{
    StrVec values;

    VectorUtils::toVec("", values);

    ASSERT_STRING_VECTOR((StrVec{""}), values);
}

void test_toVec_clearsPreviousContent(void)
{
    StrVec values = {"old", "content"};

    VectorUtils::toVec("new", values);

    ASSERT_STRING_VECTOR((StrVec{"new"}), values);
}

void test_toVec_isInverseOfToCsv(void)
{
    StrVec original = {"x", "y", "z"};
    StrVec roundTrip;

    VectorUtils::toVec(VectorUtils::toCsv(original).c_str(), roundTrip);

    ASSERT_STRING_VECTOR(original, roundTrip);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_removeDuplicates_keepsFirstOccurrenceInOriginalOrder);
    RUN_TEST(test_removeDuplicates_noDuplicates_returnsSameSequence);
    RUN_TEST(test_removeDuplicates_emptyVector_returnsEmpty);
    RUN_TEST(test_removeDuplicates_isCaseSensitive);
    RUN_TEST(test_removeDuplicates_doesNotModifyInput);
    RUN_TEST(test_removeDuplicates_largeInput_keepsOneOfEach);

    RUN_TEST(test_sortAndRemoveDuplicates_returnsSortedUniqueValues);
    RUN_TEST(test_sortAndRemoveDuplicates_emptyVector_returnsEmpty);

    RUN_TEST(test_toCsv_strings_joinsWithDefaultComma);
    RUN_TEST(test_toCsv_ints_usesGivenSeparator);
    RUN_TEST(test_toCsv_singleElement_hasNoSeparator);
    RUN_TEST(test_toCsv_emptyVector_isEmpty);

    RUN_TEST(test_toVec_splitsOnComma);
    RUN_TEST(test_toVec_usesGivenSeparator);
    RUN_TEST(test_toVec_keepsEmptyFieldsAndWhitespace);
    RUN_TEST(test_toVec_emptyString_givesOneEmptyField);
    RUN_TEST(test_toVec_clearsPreviousContent);
    RUN_TEST(test_toVec_isInverseOfToCsv);

    return UNITY_END();
}

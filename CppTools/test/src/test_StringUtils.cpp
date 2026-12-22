#include <list>
#include <string>
#include <vector>

#include "test_helpers.h"
#include "utils/StringUtils.h"

void setUp(void) {}
void tearDown(void) {}

//
// toLower / toUpper (in place)
//

void test_toLower_convertsUppercaseLetters(void)
{
    std::string str = "Hello World";

    StringUtils::toLower(str);

    TEST_ASSERT_EQUAL_STRING("hello world", str.c_str());
}

void test_toUpper_convertsLowercaseLetters(void)
{
    std::string str = "Hello World";

    StringUtils::toUpper(str);

    TEST_ASSERT_EQUAL_STRING("HELLO WORLD", str.c_str());
}

void test_toLower_keepsDigitsAndPunctuation(void)
{
    std::string str = "A1-B2_C3!";

    StringUtils::toLower(str);

    TEST_ASSERT_EQUAL_STRING("a1-b2_c3!", str.c_str());
}

void test_toLower_keepsNonAsciiBytesUnchanged(void)
{
    // UTF-8 "Ã" (0xC3 0x83): bytes >= 0x80 are negative chars; they must be
    // passed to tolower() as unsigned char and come back unchanged.
    std::string str = "A\xC3\x83Z";

    StringUtils::toLower(str);

    TEST_ASSERT_EQUAL_STRING("a\xC3\x83z", str.c_str());
}

void test_toUpper_emptyString_staysEmpty(void)
{
    std::string str;

    StringUtils::toUpper(str);

    TEST_ASSERT_TRUE(str.empty());
}

//
// toLowerCopy / toUpperCopy
//

void test_toLowerCopy_returnsLowercaseCopy(void)
{
    const char* str = "Hello World";

    std::string result = StringUtils::toLowerCopy(str);

    TEST_ASSERT_EQUAL_STRING("hello world", result.c_str());
    TEST_ASSERT_EQUAL_STRING("Hello World", str);
}

void test_toUpperCopy_returnsUppercaseCopy(void)
{
    std::string result = StringUtils::toUpperCopy("Hello World");

    TEST_ASSERT_EQUAL_STRING("HELLO WORLD", result.c_str());
}

//
// lTrim / rTrim / trim (in place)
//

void test_lTrim_removesOnlyLeadingWhitespace(void)
{
    std::string str = " \t\n abc  ";

    StringUtils::lTrim(str);

    TEST_ASSERT_EQUAL_STRING("abc  ", str.c_str());
}

void test_rTrim_removesOnlyTrailingWhitespace(void)
{
    std::string str = "  abc \t\r\n";

    StringUtils::rTrim(str);

    TEST_ASSERT_EQUAL_STRING("  abc", str.c_str());
}

void test_trim_removesLeadingAndTrailingWhitespace(void)
{
    std::string str = "         abs     ";

    StringUtils::trim(str);

    TEST_ASSERT_EQUAL_STRING("abs", str.c_str());
}

void test_trim_keepsInnerWhitespace(void)
{
    std::string str = "  a b  c  ";

    StringUtils::trim(str);

    TEST_ASSERT_EQUAL_STRING("a b  c", str.c_str());
}

void test_trim_whitespaceOnly_becomesEmpty(void)
{
    std::string str = " \t \n ";

    StringUtils::trim(str);

    TEST_ASSERT_TRUE(str.empty());
}

void test_trim_emptyString_staysEmpty(void)
{
    std::string str;

    StringUtils::trim(str);

    TEST_ASSERT_TRUE(str.empty());
}

//
// ltrimCopy / rtrimCopy / trimCopy
//

void test_ltrimCopy_returnsLeftTrimmedCopy(void)
{
    TEST_ASSERT_EQUAL_STRING("abc  ", StringUtils::ltrimCopy("  abc  ").c_str());
}

void test_rtrimCopy_returnsRightTrimmedCopy(void)
{
    TEST_ASSERT_EQUAL_STRING("  abc", StringUtils::rtrimCopy("  abc  ").c_str());
}

void test_trimCopy_returnsTrimmedCopy(void)
{
    TEST_ASSERT_EQUAL_STRING("abc", StringUtils::trimCopy("  abc  ").c_str());
}

//
// toHexString
//

void test_toHexString_unsignedLong_isUppercaseWithoutPrefix(void)
{
    TEST_ASSERT_EQUAL_STRING("DEADBEEF", StringUtils::toHexString(0xDEADBEEFUL).c_str());
}

void test_toHexString_unsignedInt_formatsValue(void)
{
    TEST_ASSERT_EQUAL_STRING("FF", StringUtils::toHexString(255u).c_str());
}

void test_toHexString_unsignedShort_formatsValue(void)
{
    TEST_ASSERT_EQUAL_STRING("ABCD", StringUtils::toHexString(static_cast<unsigned short>(0xABCD)).c_str());
}

void test_toHexString_zero_isZero(void)
{
    TEST_ASSERT_EQUAL_STRING("0", StringUtils::toHexString(0u).c_str());
}

//
// toString (vector / list)
//

void test_toString_vector_joinsWithCommaAndSpace(void)
{
    std::vector<std::string> vec = {"a", "b", "c"};

    TEST_ASSERT_EQUAL_STRING("a, b, c", StringUtils::toString(vec).c_str());
}

void test_toString_vectorSingleElement_hasNoSeparator(void)
{
    std::vector<std::string> vec = {"only"};

    TEST_ASSERT_EQUAL_STRING("only", StringUtils::toString(vec).c_str());
}

void test_toString_emptyVector_isEmpty(void)
{
    std::vector<std::string> vec;

    TEST_ASSERT_EQUAL_STRING("", StringUtils::toString(vec).c_str());
}

void test_toString_list_joinsWithCommaAndSpace(void)
{
    std::list<std::string> lst = {"x", "y"};

    TEST_ASSERT_EQUAL_STRING("x, y", StringUtils::toString(lst).c_str());
}

//
// toBool
//

void test_toBool_trueIgnoringCase_isTrue(void)
{
    TEST_ASSERT_TRUE(StringUtils::toBool("true"));
    TEST_ASSERT_TRUE(StringUtils::toBool("True"));
    TEST_ASSERT_TRUE(StringUtils::toBool("TRUE"));
}

void test_toBool_one_isTrue(void)
{
    TEST_ASSERT_TRUE(StringUtils::toBool("1"));
}

void test_toBool_falseZeroAndEmpty_areFalse(void)
{
    TEST_ASSERT_FALSE(StringUtils::toBool("False"));
    TEST_ASSERT_FALSE(StringUtils::toBool("0"));
    TEST_ASSERT_FALSE(StringUtils::toBool(""));
}

void test_toBool_anyOtherText_isFalse(void)
{
    TEST_ASSERT_FALSE(StringUtils::toBool("yes"));
    TEST_ASSERT_FALSE(StringUtils::toBool(" true"));
}

//
// startsWith / endsWith
//

void test_startsWith_matchingPrefix_isTrue(void)
{
    TEST_ASSERT_TRUE(StringUtils::startsWith("Hello, World!", "Hello"));
}

void test_startsWith_differentPrefix_isFalse(void)
{
    TEST_ASSERT_FALSE(StringUtils::startsWith("Hello, World!", "World"));
}

void test_startsWith_prefixLongerThanString_isFalse(void)
{
    TEST_ASSERT_FALSE(StringUtils::startsWith("He", "Hello"));
}

void test_startsWith_emptyPrefix_isTrue(void)
{
    TEST_ASSERT_TRUE(StringUtils::startsWith("abc", ""));
}

void test_endsWith_matchingSuffix_isTrue(void)
{
    TEST_ASSERT_TRUE(StringUtils::endsWith("data.csv", ".csv"));
}

void test_endsWith_differentSuffix_isFalse(void)
{
    TEST_ASSERT_FALSE(StringUtils::endsWith("data.csv", ".txt"));
}

void test_endsWith_suffixLongerThanString_isFalse(void)
{
    TEST_ASSERT_FALSE(StringUtils::endsWith("csv", "a.csv"));
}

void test_endsWith_emptySuffix_isTrue(void)
{
    TEST_ASSERT_TRUE(StringUtils::endsWith("abc", ""));
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_toLower_convertsUppercaseLetters);
    RUN_TEST(test_toUpper_convertsLowercaseLetters);
    RUN_TEST(test_toLower_keepsDigitsAndPunctuation);
    RUN_TEST(test_toLower_keepsNonAsciiBytesUnchanged);
    RUN_TEST(test_toUpper_emptyString_staysEmpty);

    RUN_TEST(test_toLowerCopy_returnsLowercaseCopy);
    RUN_TEST(test_toUpperCopy_returnsUppercaseCopy);

    RUN_TEST(test_lTrim_removesOnlyLeadingWhitespace);
    RUN_TEST(test_rTrim_removesOnlyTrailingWhitespace);
    RUN_TEST(test_trim_removesLeadingAndTrailingWhitespace);
    RUN_TEST(test_trim_keepsInnerWhitespace);
    RUN_TEST(test_trim_whitespaceOnly_becomesEmpty);
    RUN_TEST(test_trim_emptyString_staysEmpty);

    RUN_TEST(test_ltrimCopy_returnsLeftTrimmedCopy);
    RUN_TEST(test_rtrimCopy_returnsRightTrimmedCopy);
    RUN_TEST(test_trimCopy_returnsTrimmedCopy);

    RUN_TEST(test_toHexString_unsignedLong_isUppercaseWithoutPrefix);
    RUN_TEST(test_toHexString_unsignedInt_formatsValue);
    RUN_TEST(test_toHexString_unsignedShort_formatsValue);
    RUN_TEST(test_toHexString_zero_isZero);

    RUN_TEST(test_toString_vector_joinsWithCommaAndSpace);
    RUN_TEST(test_toString_vectorSingleElement_hasNoSeparator);
    RUN_TEST(test_toString_emptyVector_isEmpty);
    RUN_TEST(test_toString_list_joinsWithCommaAndSpace);

    RUN_TEST(test_toBool_trueIgnoringCase_isTrue);
    RUN_TEST(test_toBool_one_isTrue);
    RUN_TEST(test_toBool_falseZeroAndEmpty_areFalse);
    RUN_TEST(test_toBool_anyOtherText_isFalse);

    RUN_TEST(test_startsWith_matchingPrefix_isTrue);
    RUN_TEST(test_startsWith_differentPrefix_isFalse);
    RUN_TEST(test_startsWith_prefixLongerThanString_isFalse);
    RUN_TEST(test_startsWith_emptyPrefix_isTrue);
    RUN_TEST(test_endsWith_matchingSuffix_isTrue);
    RUN_TEST(test_endsWith_differentSuffix_isFalse);
    RUN_TEST(test_endsWith_suffixLongerThanString_isFalse);
    RUN_TEST(test_endsWith_emptySuffix_isTrue);

    return UNITY_END();
}

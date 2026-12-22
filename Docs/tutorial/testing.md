# Testing: Unity

[Back to the index](index.md)

CppTools bundles the [Unity](http://www.throwtheswitch.org/unity) test
framework and uses it for its own unit tests. A test program includes
`cpptools_unity.h` **in addition to** `cpptools.h`:

```cpp
#include "cpptools.h"
#include "cpptools_unity.h"   // test code only
```

Unity lives in a separate header because it defines macros with common
names, among them `isinf` and `isnan`; in application code, they would break
`std::isinf` and `std::isnan`. Application code therefore never includes
`cpptools_unity.h`.

A Unity test program has a fixed shape:

- each test is a `void test_xxx(void)` function with `TEST_ASSERT_*` checks;
  the first failing check ends that test;
- `setUp()` and `tearDown()` run before and after **every** test, and must
  be defined, even if empty;
- `main()` runs the tests between `UNITY_BEGIN()` and `UNITY_END()`, whose
  return value is the number of failed tests, so the program's exit code
  tells CTest (or a script) whether the suite passed.

In this build of Unity the `DOUBLE` assertions are disabled; we compare
floating-point values with `TEST_ASSERT_FLOAT_WITHIN`.

## Example

```cpp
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
```

Output:

```
examples/testing.cpp:48:test_pos_findsEveryLabel:PASS
examples/testing.cpp:49:test_pos_unknownLabel_returnsNotFound:PASS
examples/testing.cpp:50:test_trimCopy_removesSpacesAtBothEnds:PASS
examples/testing.cpp:51:test_toCsv_formatsDoubles:PASS

-----------------------
4 Tests 0 Failures 0 Ignored 
OK
```

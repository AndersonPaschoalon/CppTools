// Tests of the aggregate headers cpptools.h and cpptools_unity.h.

// Regression: cpptools.h used to include the Unity test framework, whose
// isinf/isnan macros broke std::isinf/std::isnan in every program that
// included cpptools.h. These functions are compiled BEFORE Unity is
// included (by test_helpers.h below): if cpptools.h ever pulls Unity in
// again, std::isinf(x) expands to "std::(...)" and this file stops compiling.
#include "cpptools.h"
#include <cmath>
#include <limits>

static bool stdIsinfWorks()
{
    return std::isinf(std::numeric_limits<double>::infinity()) && !std::isinf(1.0);
}

static bool stdIsnanWorks()
{
    return std::isnan(std::numeric_limits<double>::quiet_NaN()) && !std::isnan(1.0);
}

// cpptools_unity.h first, so that it is what brings Unity in (test_helpers.h
// includes unity.h again, a no-op thanks to its include guard).
#include "cpptools_unity.h"
#include "test_helpers.h"

void setUp(void) {}
void tearDown(void) {}

void test_cpptoolsHeader_doesNotBreakStdIsinf(void)
{
    TEST_ASSERT_TRUE(stdIsinfWorks());
}

void test_cpptoolsHeader_doesNotBreakStdIsnan(void)
{
    TEST_ASSERT_TRUE(stdIsnanWorks());
}

void test_cpptoolsUnityHeader_providesTestHeaderMacro(void)
{
#ifdef TEST_HEADER
    TEST_PASS();
#else
    TEST_FAIL_MESSAGE("cpptools_unity.h should provide TEST_HEADER (unity_custom.h)");
#endif
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_cpptoolsHeader_doesNotBreakStdIsinf);
    RUN_TEST(test_cpptoolsHeader_doesNotBreakStdIsnan);
    RUN_TEST(test_cpptoolsUnityHeader_providesTestHeaderMacro);
    return UNITY_END();
}

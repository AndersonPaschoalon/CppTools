// Smoke tests for the bundled plog and the plog_easy_init() helper.
// plog keeps a global logger, so this executable initializes it only through
// plog_easy_init() and the tests share that state (in the order below).

#include <string>

#include "test_helpers.h"
#include "plog/plog_custom.h"

static test_helpers::TempDir tmp;
static std::string logFile;

static size_t countOccurrences(const std::string& text, const std::string& needle)
{
    size_t count = 0;
    for (size_t pos = text.find(needle); pos != std::string::npos; pos = text.find(needle, pos + 1))
    {
        ++count;
    }
    return count;
}

void setUp(void) {}
void tearDown(void) {}

void test_plogEasyInit_returnsZero(void)
{
    // Regression: declared int without a return statement (undefined
    // behavior; with optimizations off it crashed with SIGILL).
    TEST_ASSERT_EQUAL_INT(0, plog_easy_init(plog::debug, logFile.c_str()));
}

void test_plogEasyInit_messagesAreWrittenToTheLogFile(void)
{
    PLOGI << "message-to-file";

    TEST_ASSERT_EQUAL_UINT64(1, countOccurrences(test_helpers::readTextFile(logFile), "message-to-file"));
}

void test_plogEasyInit_messagesAboveSeverityAreFiltered(void)
{
    PLOGV << "verbose-is-filtered";

    TEST_ASSERT_EQUAL_UINT64(0, countOccurrences(test_helpers::readTextFile(logFile), "verbose-is-filtered"));
}

void test_plogEasyInit_secondCall_doesNotDuplicateMessages(void)
{
    // Regression: each call attached the appenders again.
    TEST_ASSERT_EQUAL_INT(0, plog_easy_init(plog::debug, logFile.c_str()));

    PLOGI << "written-once";

    TEST_ASSERT_EQUAL_UINT64(1, countOccurrences(test_helpers::readTextFile(logFile), "written-once"));
}

void test_plogEasyInit_secondCall_updatesSeverity(void)
{
    plog_easy_init(plog::error, logFile.c_str());

    PLOGI << "info-after-error-level";

    TEST_ASSERT_EQUAL_UINT64(0, countOccurrences(test_helpers::readTextFile(logFile), "info-after-error-level"));
}

void test_logLine_showsFileNameLineAndFunction(void)
{
    int line = __LINE__ + 1;
    PLOGE << "located-message";

    std::string text = test_helpers::readTextFile(logFile);
    size_t end = text.find("located-message");
    TEST_ASSERT_TRUE(end != std::string::npos);
    std::string logLine = text.substr(text.rfind('\n', end) + 1, end - text.rfind('\n', end) - 1);
    std::string location = "[test_plog_custom.cpp:" + std::to_string(line) + " test_logLine_showsFileNameLineAndFunction] ";

    TEST_ASSERT_TRUE_MESSAGE(logLine.find(location) != std::string::npos, logLine.c_str());
    // Only the file name: no directory of the source path.
    TEST_ASSERT_TRUE_MESSAGE(logLine.find("/test_plog_custom.cpp") == std::string::npos, logLine.c_str());
}

void test_baseName_dropsTheDirectories(void)
{
    TEST_ASSERT_EQUAL_STRING("main.cpp", plog::FileLineFormatter::baseName("/src/app/main.cpp"));
    TEST_ASSERT_EQUAL_STRING("main.cpp", plog::FileLineFormatter::baseName("src\\app\\main.cpp"));
    TEST_ASSERT_EQUAL_STRING("main.cpp", plog::FileLineFormatter::baseName("main.cpp"));
    TEST_ASSERT_EQUAL_STRING("", plog::FileLineFormatter::baseName(""));
    TEST_ASSERT_EQUAL_STRING("", plog::FileLineFormatter::baseName(NULL));
}

void test_oldDebugMacros_areGone(void)
{
    // FLAG_PLOG_DEBUG and the _PLOG_* macros were removed in 0.2.0.0: they
    // logged every message with severity "none". Use PLOGI, PLOGE, ...
#if defined(_PLOG_INFO) || defined(_PLOG_ERROR) || defined(_PLOG_DEBUG)
    TEST_FAIL_MESSAGE("the _PLOG_* macros should no longer exist");
#else
    TEST_PASS();
#endif
}

int main(void)
{
    // One log file for the whole executable (plog_easy_init binds it once).
    tmp.create();
    logFile = tmp.file("plog_test.log");

    UNITY_BEGIN();

    RUN_TEST(test_plogEasyInit_returnsZero);
    RUN_TEST(test_plogEasyInit_messagesAreWrittenToTheLogFile);
    RUN_TEST(test_plogEasyInit_messagesAboveSeverityAreFiltered);
    RUN_TEST(test_plogEasyInit_secondCall_doesNotDuplicateMessages);
    RUN_TEST(test_logLine_showsFileNameLineAndFunction);
    RUN_TEST(test_baseName_dropsTheDirectories);
    RUN_TEST(test_oldDebugMacros_areGone);
    RUN_TEST(test_plogEasyInit_secondCall_updatesSeverity);

    int failures = UNITY_END();
    tmp.remove();
    return failures;
}

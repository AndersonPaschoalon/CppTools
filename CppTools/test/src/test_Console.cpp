#include <chrono>
#include <string>
#include <thread>
#include <vector>

#include "test_helpers.h"
#include "console/Console.h"

void setUp(void) {}
void tearDown(void) {}

/// Polls hasCommandFinished() for up to 5 s; returns false on timeout.
static bool waitUntilFinished(Console& console)
{
    for (int i = 0; i < 5000; ++i)
    {
        if (console.hasCommandFinished())
        {
            return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return false;
}

//
// printTable
//

void test_printTable_alignsColumnsToWidestCell(void)
{
    test_helpers::CoutCapture out;

    Console::printTable({"Name", "Age"}, {{"Alice", "30"}, {"Bob", "4"}});

    TEST_ASSERT_EQUAL_STRING(
        "Name  Age \n"
        "----- --- \n"
        "Alice 30  \n"
        "Bob   4   \n",
        out.str().c_str());
}

void test_printTable_shortRow_isPaddedWithEmptyCells(void)
{
    // Regression: rows shorter than the labels were read out of bounds.
    test_helpers::CoutCapture out;

    Console::printTable({"A", "B"}, {{"1"}});

    TEST_ASSERT_EQUAL_STRING("A B \n- - \n1   \n", out.str().c_str());
}

void test_printTable_noRows_printsHeaderAndSeparator(void)
{
    test_helpers::CoutCapture out;

    Console::printTable({"Col"}, {});

    TEST_ASSERT_EQUAL_STRING("Col \n--- \n", out.str().c_str());
}

//
// executeCommandBlock
//

void test_executeCommandBlock_capturesStdout(void)
{
    std::string output;

    int status = Console::executeCommandBlock("printf 'hello\\nworld'", output);

    TEST_ASSERT_EQUAL_INT(0, status);
    TEST_ASSERT_EQUAL_STRING("hello\nworld", output.c_str());
}

void test_executeCommandBlock_returnsCommandExitCode(void)
{
    // Regression: the raw pclose() status (3 << 8 = 768) was returned.
    std::string output;

    TEST_ASSERT_EQUAL_INT(3, Console::executeCommandBlock("exit 3", output));
}

void test_executeCommandBlock_outputLongerThanBuffer_isComplete(void)
{
    std::string output;

    Console::executeCommandBlock("head -c 1000 /dev/zero | tr '\\0' x", output);

    TEST_ASSERT_EQUAL_STRING(std::string(1000, 'x').c_str(), output.c_str());
}

//
// executeCommandAsync / hasCommandFinished / commandResponse
//

void test_commandResponse_beforeAnyCommand_isMinusOneAndEmpty(void)
{
    Console console;
    std::string output = "unchanged";

    TEST_ASSERT_EQUAL_INT(-1, console.commandResponse(output));
    TEST_ASSERT_EQUAL_STRING("", output.c_str());
}

void test_executeCommandAsync_capturesStdoutAndExitCode(void)
{
    Console console;
    std::string output;

    TEST_ASSERT_TRUE(console.executeCommandAsync("printf async; exit 2"));
    TEST_ASSERT_TRUE(waitUntilFinished(console));

    TEST_ASSERT_EQUAL_INT(2, console.commandResponse(output));
    TEST_ASSERT_EQUAL_STRING("async", output.c_str());
}

void test_executeCommandAsync_whileRunning_rejectsSecondCommand(void)
{
    Console console;
    TEST_ASSERT_TRUE(console.executeCommandAsync("sleep 0.3"));

    TEST_ASSERT_FALSE(console.hasCommandFinished());
    TEST_ASSERT_FALSE(console.executeCommandAsync("true"));

    TEST_ASSERT_TRUE(waitUntilFinished(console));
}

void test_executeCommandAsync_afterFinish_acceptsNewCommand(void)
{
    Console console;
    std::string output;
    console.executeCommandAsync("printf one");
    TEST_ASSERT_TRUE(waitUntilFinished(console));

    TEST_ASSERT_TRUE(console.executeCommandAsync("printf two"));
    TEST_ASSERT_TRUE(waitUntilFinished(console));

    console.commandResponse(output);
    TEST_ASSERT_EQUAL_STRING("two", output.c_str());
}

void test_executeCommandAsync_callerBufferReleased_runsOriginalCommand(void)
{
    // Regression: the thread kept the caller's pointer, which may dangle.
    Console console;
    std::string output;
    {
        std::string command = "sleep 0.1; printf original";
        TEST_ASSERT_TRUE(console.executeCommandAsync(command.c_str()));
        command.assign(command.size(), 'X');
    }

    TEST_ASSERT_TRUE(waitUntilFinished(console));

    TEST_ASSERT_EQUAL_INT(0, console.commandResponse(output));
    TEST_ASSERT_EQUAL_STRING("original", output.c_str());
}

void test_destructor_waitsForRunningCommand(void)
{
    // Regression: the detached thread wrote into a destroyed Console.
    auto start = std::chrono::steady_clock::now();
    {
        Console console;
        TEST_ASSERT_TRUE(console.executeCommandAsync("sleep 0.2"));
    }
    auto elapsed = std::chrono::steady_clock::now() - start;

    TEST_ASSERT_TRUE(elapsed >= std::chrono::milliseconds(150));
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_printTable_alignsColumnsToWidestCell);
    RUN_TEST(test_printTable_shortRow_isPaddedWithEmptyCells);
    RUN_TEST(test_printTable_noRows_printsHeaderAndSeparator);

    RUN_TEST(test_executeCommandBlock_capturesStdout);
    RUN_TEST(test_executeCommandBlock_returnsCommandExitCode);
    RUN_TEST(test_executeCommandBlock_outputLongerThanBuffer_isComplete);

    RUN_TEST(test_commandResponse_beforeAnyCommand_isMinusOneAndEmpty);
    RUN_TEST(test_executeCommandAsync_capturesStdoutAndExitCode);
    RUN_TEST(test_executeCommandAsync_whileRunning_rejectsSecondCommand);
    RUN_TEST(test_executeCommandAsync_afterFinish_acceptsNewCommand);
    RUN_TEST(test_executeCommandAsync_callerBufferReleased_runsOriginalCommand);
    RUN_TEST(test_destructor_waitsForRunningCommand);

    return UNITY_END();
}

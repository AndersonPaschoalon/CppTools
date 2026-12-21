#include <chrono>
#include <string>
#include <thread>
#include <vector>

#include "test_helpers.h"
#include "thread/TSQueue.h"

void setUp(void) {}
void tearDown(void) {}

void test_newQueue_isEmpty(void)
{
    TSQueue<int> queue;

    TEST_ASSERT_TRUE(queue.empty());
}

void test_push_makesQueueNotEmpty(void)
{
    TSQueue<int> queue;

    queue.push(1);

    TEST_ASSERT_FALSE(queue.empty());
}

void test_tryPop_emptyQueue_returnsFalseAndKeepsValue(void)
{
    TSQueue<int> queue;
    int value = 7;

    TEST_ASSERT_FALSE(queue.try_pop(value));
    TEST_ASSERT_EQUAL_INT(7, value);
}

void test_tryPop_returnsValuesInFifoOrder(void)
{
    TSQueue<std::string> queue;
    std::string value;
    queue.push("first");
    queue.push("second");

    TEST_ASSERT_TRUE(queue.try_pop(value));
    TEST_ASSERT_EQUAL_STRING("first", value.c_str());
    TEST_ASSERT_TRUE(queue.try_pop(value));
    TEST_ASSERT_EQUAL_STRING("second", value.c_str());
    TEST_ASSERT_TRUE(queue.empty());
}

void test_waitAndPop_valueAvailable_returnsImmediately(void)
{
    TSQueue<int> queue;
    int value = 0;
    queue.push(42);

    queue.wait_and_pop(value);

    TEST_ASSERT_EQUAL_INT(42, value);
}

void test_waitAndPop_blocksUntilAnotherThreadPushes(void)
{
    TSQueue<int> queue;
    int value = 0;
    std::thread producer([&queue]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        queue.push(99);
    });

    queue.wait_and_pop(value);
    producer.join();

    TEST_ASSERT_EQUAL_INT(99, value);
}

void test_concurrentProducers_noValueIsLost(void)
{
    const int producers = 4;
    const int perProducer = 1000;
    TSQueue<int> queue;
    std::vector<std::thread> threads;
    for (int p = 0; p < producers; ++p)
    {
        threads.emplace_back([&queue, perProducer]() {
            for (int i = 1; i <= perProducer; ++i) queue.push(i);
        });
    }
    for (auto& t : threads) t.join();

    long sum = 0;
    int count = 0;
    int value = 0;
    while (queue.try_pop(value)) { sum += value; ++count; }

    TEST_ASSERT_EQUAL_INT(producers * perProducer, count);
    TEST_ASSERT_EQUAL_INT64(static_cast<long>(producers) * perProducer * (perProducer + 1) / 2, sum);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_newQueue_isEmpty);
    RUN_TEST(test_push_makesQueueNotEmpty);
    RUN_TEST(test_tryPop_emptyQueue_returnsFalseAndKeepsValue);
    RUN_TEST(test_tryPop_returnsValuesInFifoOrder);
    RUN_TEST(test_waitAndPop_valueAvailable_returnsImmediately);
    RUN_TEST(test_waitAndPop_blocksUntilAnotherThreadPushes);
    RUN_TEST(test_concurrentProducers_noValueIsLost);

    return UNITY_END();
}

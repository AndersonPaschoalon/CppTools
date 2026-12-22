# Threads: TSQueue

[Back to the index](index.md)

`TSQueue<T>` is a FIFO queue that several threads can use at the same time
without explicit locks. It is the usual way to hand work from producer
threads to consumer threads:

- `push(value)` adds an item and wakes up one waiting consumer;
- `wait_and_pop(value)` **blocks** until an item is available;
- `try_pop(value)` **never blocks**: it returns false when the queue is
  empty;
- `empty()` tells whether the queue is empty at that instant (another thread
  may change it right after).

A blocked `wait_and_pop` only returns when something arrives, so a consumer
needs a way to know that the work is over. The example uses a sentinel
value (an empty string) pushed after every producer has finished.

## Example

```cpp
// Tutorial: thread (TSQueue).
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "cpptools.h"

int main()
{
    // A thread-safe FIFO: producers push, consumers pop, no explicit locks.
    TSQueue<std::string> queue;

    // Two producers.
    std::vector<std::thread> producers;
    for (int p = 0; p < 2; p++)
    {
        producers.emplace_back([&queue, p]() {
            for (int i = 0; i < 3; i++)
            {
                queue.push("job " + std::to_string(p) + "." + std::to_string(i));
            }
        });
    }

    // One consumer: wait_and_pop() blocks until an item arrives; an empty
    // string is our "no more work" marker.
    int handled = 0;
    std::thread consumer([&queue, &handled]() {
        std::string job;
        for (;;)
        {
            queue.wait_and_pop(job);
            if (job.empty())
            {
                break;
            }
            handled++;
        }
    });

    for (std::thread& t : producers)
    {
        t.join();
    }
    queue.push("");  // stop the consumer
    consumer.join();
    std::cout << "handled " << handled << " jobs\n";  // 6

    // try_pop() never blocks: it returns false when the queue is empty.
    std::string item;
    std::cout << std::boolalpha << queue.try_pop(item) << "\n";  // false
    return 0;
}
```

Output:

```
handled 6 jobs
false
```

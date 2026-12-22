# Console: running commands and printing tables

[Back to the index](index.md)

`Console` runs shell commands and captures what they print. There are two
ways to run one:

- `Console::executeCommandBlock(command, out)` is static and **blocks**
  until the command ends. It returns the command's **exit code** (0 to
  255), or -1 if the command could not be run, and stores its standard
  output in `out`.
- `executeCommandAsync(command)` starts the command in a background thread
  and returns at once. We then poll `hasCommandFinished()` and collect the
  result with `commandResponse(out)`, which returns the exit code. One
  `Console` object runs one background command at a time; its destructor
  waits for a command still running.

Only the standard output is captured. To capture errors too, redirect them
in the command itself (`"make 2>&1"`).

`Console::printTable(labels, rows)` prints aligned columns, which is handy
for summaries at the end of a run. Short rows are padded with empty cells.

## Example

```cpp
// Tutorial: console (Console).
#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "cpptools.h"

int main()
{
    // Run a shell command and wait for it: the return value is the exit code.
    std::string out;
    int code = Console::executeCommandBlock("echo hello from the shell", out);
    std::cout << "exit code " << code << ", output: " << out;

    code = Console::executeCommandBlock("exit 3", out);
    std::cout << "exit code " << code << "\n";  // 3

    // Run a command in the background and poll for its end.
    Console console;
    console.executeCommandAsync("sleep 0.2; echo done");
    while (!console.hasCommandFinished())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));  // do other work here
    }
    code = console.commandResponse(out);
    std::cout << "async exit code " << code << ", output: " << out;

    // Print a table with aligned columns.
    Console::printTable({"variable", "family", "parameters"},
                        {{"Nsession", "pareto", "1:1.7"},
                         {"IAobj", "weibull", "0.7:2.1"},
                         {"Tis", "exponential", "0.002"}});
    return 0;
}
```

Output:

```
exit code 0, output: hello from the shell
exit code 3
async exit code 0, output: done
variable family      parameters 
-------- ----------- ---------- 
Nsession pareto      1:1.7      
IAobj    weibull     0.7:2.1    
Tis      exponential 0.002      
```

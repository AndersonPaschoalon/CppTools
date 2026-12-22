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

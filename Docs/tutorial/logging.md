# Logging: plog

[Back to the index](index.md)

CppTools bundles [plog](https://github.com/SergiusTheBest/plog), a
header-only logging library, and adds one helper to configure it in a single
call:

```cpp
plog_easy_init(plog::info, "app.log");                 // severity, file
plog_easy_init(plog::debug, "app.log", 800000, 5);     // + max file size (bytes), max files
```

It attaches two outputs (*appenders*) to the default logger:

- a **rolling file**: when the file reaches the maximum size, it is renamed
  and a new one is started, keeping at most the given number of files. Each
  line has the full format of `plog::FileLineFormatter`: date and time,
  severity, thread id, `[file:line function]` and the message. The file is
  only the name of the source file, without its directories;
- the **console**, with the message only, colored by severity.

We write messages with the stream macros `PLOGV`, `PLOGD`, `PLOGI`, `PLOGW`,
`PLOGE`, `PLOGF` (verbose, debug, info, warning, error, fatal); the `_IF`
variants take a condition. A message below the configured severity is
discarded without being formatted. Calling `plog_easy_init` again only
changes the severity: the outputs are attached once, so no message is ever
written twice.

The file name comes from `PLOG_CAPTURE_FILE`, which the
`cpptools::cpptools` CMake target defines for us. Without it (a build that
does not use the target, and includes another plog header before
`cpptools.h`), the location falls back to `[function@line]`.

plog itself has more to offer (other formatters, CSV output, several
loggers); see its [documentation](https://github.com/SergiusTheBest/plog).

## Example

```cpp
// Tutorial: logging (plog, initialized with plog_easy_init).
#include <iostream>

#include "cpptools.h"

int main()
{
    // One call sets up two outputs: a rolling log file (full format: date,
    // severity, thread, function@line, message) and the console (message
    // only, colored by severity). Messages below the severity are dropped.
    OSUtils::deleteFileIfExists("tutorial.log");  // start this run with an empty log
    plog_easy_init(plog::info, "tutorial.log");

    PLOGI << "capture opened, " << 1200 << " packets";   // written
    PLOGW << "3 packets without a TCP header were skipped";
    PLOGD << "not written: debug is below info";

    // The severity can be changed at any moment (later calls of
    // plog_easy_init only change the severity; the file stays the same).
    plog_easy_init(plog::debug, "tutorial.log");
    PLOGD << "now debug messages are written too";

    // Conditional logging.
    int ignored = 0;
    PLOGW_IF(ignored > 0) << "not written: the condition is false";

    std::cout << "see tutorial.log\n";
    return 0;
}
```

Console output:

```
capture opened, 1200 packets
3 packets without a TCP header were skipped
now debug messages are written too
see tutorial.log
```

Contents of `tutorial.log`:

```
2026-12-22 11:16:28.960 INFO  [1323033] [logging.cpp:14 main] capture opened, 1200 packets
2026-12-22 11:16:28.960 WARN  [1323033] [logging.cpp:15 main] 3 packets without a TCP header were skipped
2026-12-22 11:16:28.960 DEBUG [1323033] [logging.cpp:21 main] now debug messages are written too
```

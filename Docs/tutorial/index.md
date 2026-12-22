# CppTools tutorial

This tutorial walks through each module of CppTools with short, real
examples. It does not list every method: it shows, for each module, the
calls we reach for most often and the pitfalls worth knowing. The header
comments remain the reference for the full API.

Every example in this tutorial is a complete program in
[`examples/`](examples/). The CMake build compiles and runs all of them as
tests (`tutorial_<module>` in `ctest`), so the code shown here is the code
that runs. To try them:

```bash
cd CppTools
./buildAndTest.sh                 # builds the library, the tests and the examples
cd build/tutorial && ../tutorial_csv
```

## Using CppTools in a project

A CMake project fetches CppTools from GitHub and links one target (see the
README):

```cmake
include(FetchContent)
FetchContent_Declare(cpptools
    GIT_REPOSITORY https://github.com/AndersonPaschoalon/CppTools.git
    GIT_TAG        cpptools_0.2.0.0
    SOURCE_SUBDIR  CppTools)
FetchContent_MakeAvailable(cpptools)
target_link_libraries(your_target PRIVATE cpptools::cpptools)
```

Application code then includes a single header:

```cpp
#include "cpptools.h"
```

Test code also includes `cpptools_unity.h`, which brings in the Unity test
framework. We keep Unity out of `cpptools.h` on purpose: its macros (such
as `isinf` and `isnan`) would leak into every program that uses the
library. See [Testing](testing.md).

## Modules

| Module | Header(s) | What it gives us | Chapter |
|---|---|---|---|
| utils | `utils/StringUtils.h`, `utils/VectorUtils.h`, `utils/OSUtils.h` | trimming, case, prefixes; splitting, joining and deduplicating lists; small file helpers | [Utilities](utils.md) |
| console | `console/Console.h` | running shell commands (blocking or in the background), printing tables | [Console](console.md) |
| csv | `csv/CsvParser.h` | reading and writing CSV files with a header | [CSV files](csv.md) |
| thread | `thread/TSQueue.h` | a thread-safe FIFO queue for producer/consumer code | [Threads](thread.md) |
| plog | `plog/plog_custom.h` (bundled [plog](https://github.com/SergiusTheBest/plog)) | logging to a rolling file and to the console | [Logging](logging.md) |
| rapidxml | `rapidxml/*.hpp` (bundled [rapidxml](https://rapidxml.sourceforge.net)) | parsing, navigating and writing XML | [XML](xml.md) |
| unity | `cpptools_unity.h` (bundled [Unity](http://www.throwtheswitch.org/unity)) | unit tests | [Testing](testing.md) |

`cpptools.h` includes every module above except Unity. The `tlog/` and
`wild/` folders hold older logging experiments that `cpptools.h` does not
include; new code should use plog.

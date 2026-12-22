----

Version 0.2.0.0
Author: Anderson Paschoalon

* Major Changes (MAJOR):
    - `VectorUtils::removeDuplicates` now keeps the original order (first occurrence of each value).
      The previous behavior (sorted result) is available as `VectorUtils::sortAndRemoveDuplicates`.
    - `CsvParser::load` replaces previously loaded headers/data and rewinds `getNextLine` (it used to append).
    - `Console::executeCommandBlock` returns the command exit code (0-255, or -1), like `executeCommandAsync`;
      it used to return the raw `pclose()` status (e.g. 768 for exit code 3).
    - Build system: CMake replaces the Makefile. The `make pkg` tarball is gone; projects fetch a
      release tag with CMake `FetchContent` and link `cpptools::cpptools` (see README).
    - `cpptools.h` no longer includes the Unity test framework, whose `isinf`/`isnan` macros broke
      `std::isinf`/`std::isnan` in every program that included it. Test code includes the new
      `cpptools_unity.h`, and defines `setUp()`/`tearDown()` (Unity's stubs are not enabled).

* New Features (MINOR):
    - `CsvParser::NOT_FOUND`, the value returned by `pos()` for an unknown label.
    - `VectorUtils::toCsv` is usable (defined in the header) and the separator defaults to ','.
    - Unit tests rewritten: one Unity executable per module (`test/src/test_<Module>.cpp`),
      isolated temp files, no console output; `ctest` (or `buildAndTest.sh`) runs them all and fails on any failure.
    - CMake target `cpptools::cpptools` carries its include directories and links `Threads::Threads`.
      The library is static by default (`-DBUILD_SHARED_LIBS=ON` for a shared one), and its unit tests are
      built only when CppTools is the top-level project (`CPPTOOLS_BUILD_TESTS`).
    - `cpptools.h` includes rapidxml (`rapidxml.hpp`, `_iterators`, `_print`, `_utils`); it was commented out.
    - Tutorial (`Docs/tutorial/`): one chapter per module. Its examples are complete programs, built and
      run by `ctest` as `tutorial_<module>` (`CPPTOOLS_BUILD_EXAMPLES`), so they cannot go stale.

* Bug Fixes (PATCH):
    - `plog_easy_init` had no `return` (undefined behavior, crashed with SIGILL); calling it twice
      duplicated every message. `plog_custom.h` got an include guard.
    - `CsvParser::load`: empty fields were dropped ("a,,b" -> 2 columns); lines over 1023 chars were split;
      a blank first line was read out of bounds.
    - `CsvParser::save`: file name copied into a fixed 1024-byte buffer (stack overflow).
    - `CsvParser::clear` did not rewind `getNextLine`.
    - `Console::printTable`: out-of-bounds read on rows shorter than the labels.
    - `Console::executeCommandAsync`: kept the caller's command pointer (could dangle), the worker thread
      could write into a destroyed `Console`, and a failure to create the thread left it "in progress" forever.
    - `StringUtils::toLower/toUpper/toBool`: non-ASCII chars passed to `tolower`/`toupper` as negative values.
    - rapidxml: `rapidxml_iterators.hpp` did not compile (`typedef typename`); `rapidxml_print.hpp` warned
      about an unused parameter under `-Wextra`.
    - Build: `-Werror=return-type`; no warnings left in the library sources.

* Known Issues:
    - `_PLOG_*` macros in `plog_custom.h` all map to `PLOG_NONE` (under review).
    - CSV quoting/escaping is not supported.

----

Version 0.1.0.0
Author: Anderson Paschoalon

* Major Changes (MAJOR):
    - Signature of `StringUtils::toLower` changed from `static std::string toLower(const char* str)` to `void toLower(std::string& str)`. 
    - all const std::string were changed to const char *;
    - New Folder Structure, no OS specific build. 

* New Features (MINOR):
    - Supports debug on VsCode enviroment. Just run debug_cpptools.
    - TEST_HEADER on unity tests.
    - CsvParser: new methods.
    - StringUtils: new methods.
    - new unity tests.
    - now, supports PLOG.
    - new class VectorUtils

* Bug Fixes (PATCH):
    - CscParser class fixed;

* Misc:
    - N/A

* Known Issues:
    - Wild log not yet supported
    - Rapdixml not yet supported
    - a lot of warnings


----

Version 0.0.0.1
Author: Anderson Paschoalon

* Major Changes (MAJOR):
    - N/A

* New Features (MINOR):
    - N/A

* Bug Fixes (PATCH):
    - N/A

* Misc:
    - First version

* Known Issues:
    - CscParser not working.


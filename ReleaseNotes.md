# CppTools release notes

## Version [v0.2.0.0](https://github.com/AndersonPaschoalon/CppTools/releases/tag/v0.2.0.0)

#### Summary

This release fixes the bugs found while using CppTools in OpenLiTGen, rewrites
the unit tests, and replaces the Makefile with CMake: projects now fetch a
release tag straight from GitHub instead of copying binaries. It also adds a
tutorial with one chapter per module. From this version on, tags follow the
`vX.Y.Z.W` pattern (the older `cpptools_X.Y.Z.W` tags are kept, with `v*`
aliases). Known issue: CSV quoting and escaping are not supported.

#### Major changes

- None.

#### Minor changes

- `VectorUtils::removeDuplicates` now keeps the original order (the first
  occurrence of each value). The previous behavior, a sorted result, is
  available as `VectorUtils::sortAndRemoveDuplicates`.
- `CsvParser::load` replaces the headers and data loaded before and rewinds
  `getNextLine`; it used to append to them.
- `Console::executeCommandBlock` returns the exit code of the command (0 to
  255, or -1), like `executeCommandAsync`; it used to return the raw
  `pclose()` status (for example, 768 for exit code 3).
- Build system: CMake replaces the Makefile, and the `make pkg` tarball is
  gone. Projects fetch a release tag with CMake's `FetchContent` and link the
  `cpptools::cpptools` target (see the README). The target carries its
  include directories and links `Threads::Threads`; the library is static by
  default (`-DBUILD_SHARED_LIBS=ON` builds a shared one), and the unit tests
  and tutorial examples are built only when CppTools is the top-level
  project (`CPPTOOLS_BUILD_TESTS`, `CPPTOOLS_BUILD_EXAMPLES`).
- `cpptools.h` no longer includes the Unity test framework, whose `isinf` and
  `isnan` macros broke `std::isinf` and `std::isnan` in every program that
  included it. Test code includes the new `cpptools_unity.h` and defines
  `setUp()` and `tearDown()` (Unity's stubs are not enabled).
- `FLAG_PLOG_DEBUG` and the `_PLOG_*` macros of `plog_custom.h` are removed:
  they logged every message with severity `none`, which no filter stops. Use
  plog's own macros (`PLOGI`, `PLOGE`, ...), which keep the real severity.

#### Features

- `CsvParser::NOT_FOUND`, the value returned by `pos()` for an unknown label.
- `plog::FileLineFormatter`: like plog's `TxtFormatter`, but the location is
  `[file:line function]`, with the source file name only (no directories).
  `plog_easy_init` writes the log file with it, and the `cpptools::cpptools`
  target defines `PLOG_CAPTURE_FILE` so that plog records the file.
- `cpptools.h` includes rapidxml (`rapidxml.hpp` and its `_iterators`,
  `_print` and `_utils` headers), which was commented out.
- Unit tests rewritten: one Unity executable per module
  (`test/src/test_<Module>.cpp`), with isolated temporary files and no
  console output. `ctest` (or `buildAndTest.sh`) runs them all and fails if
  any of them fails.
- Tutorial (`Docs/tutorial/`): one chapter per module. Its examples are
  complete programs, built and run by `ctest` as `tutorial_<module>`, so they
  cannot go stale.

#### Fixes

- `plog_easy_init` had no `return` (undefined behavior; it crashed with
  `SIGILL`), and calling it twice duplicated every message. `plog_custom.h`
  got an include guard.
- `CsvParser::load`: empty fields were dropped (`a,,b` gave 2 columns), lines
  over 1023 characters were split, and a blank first line was read out of
  bounds.
- `CsvParser::save` copied the file name into a fixed 1024-byte buffer (stack
  overflow).
- `CsvParser::clear` did not rewind `getNextLine`.
- `Console::printTable` read out of bounds on rows shorter than the labels.
- `Console::executeCommandAsync` kept the caller's command pointer (which
  could dangle), its worker thread could write into a destroyed `Console`,
  and a failure to create the thread left the command "in progress" forever.
- `StringUtils::toLower`, `toUpper` and `toBool` passed non-ASCII characters
  to `tolower`/`toupper` as negative values.
- `VectorUtils::toCsv` could not be used: its template was not defined in the
  header. The separator now defaults to `,`.
- rapidxml: `rapidxml_iterators.hpp` did not compile (`typedef typename`),
  and `rapidxml_print.hpp` warned about an unused parameter under `-Wextra`.
- Build: `-Werror=return-type`; no warnings are left in the library sources.

----

## Version [v0.1.0.0](https://github.com/AndersonPaschoalon/CppTools/releases/tag/v0.1.0.0)

#### Summary

A new folder structure without OS-specific builds, new utilities
(`VectorUtils`, plog support) and new methods in `CsvParser` and
`StringUtils`. Known issues: the Wild logging library and rapidxml are not
supported yet, and the build has many warnings.

#### Major changes

- None.

#### Minor changes

- The signature of `StringUtils::toLower` changed from
  `static std::string toLower(const char* str)` to
  `void toLower(std::string& str)`.
- Every `const std::string` parameter became `const char*`.
- New folder structure, with no OS-specific build.

#### Features

- Debugging in VS Code: run the `debug_cpptools` configuration.
- `TEST_HEADER` for Unity tests.
- `CsvParser`: new methods.
- `StringUtils`: new methods.
- New Unity tests.
- plog support.
- New class `VectorUtils`.

#### Fixes

- `CsvParser` fixed.

----

## Version [v0.0.0.1](https://github.com/AndersonPaschoalon/CppTools/releases/tag/v0.0.0.1)

#### Summary

First version. Known issue: `CsvParser` does not work.

#### Major changes

- None.

#### Minor changes

- None.

#### Features

- None.

#### Fixes

- None.

----

## Template for new entries

The rules of this file (version numbers, sections, layout) are in the
release notes style of our projects. A new version copies the template
below to the top of the file.

```markdown
## Version [vX.Y.Z.W](link-to-the-tag)

#### Summary

One short paragraph: what this release is about. Known issues, if any.

#### Major changes

- Changes listed here increment X.
- From v1 on: changes that break the API or the behavior.
- The v1 milestone: the release that sets the API and the behavior in
  stone ("this is already a stable application"). It moves the version
  from v0.* to v1.

#### Minor changes

- Changes listed here increment Y.
- Business-level changes that required internal refactoring.
- New API parameters that keep backward compatibility.
- Any API change before v1: in a v0.* version, an API change increments
  Y, not X.

#### Features

- Changes listed here increment Z.
- New functionality or improvements that require no refactoring.

#### Fixes

- Changes listed here increment W.
- No new feature, behavior or business logic: only fixes to something
  that is broken, or might break. A fix may still require refactoring.
```

A section with no changes keeps its heading and lists `None.`. The newest
version is always at the top, previous entries are never removed, and
entries are separated by `----`.

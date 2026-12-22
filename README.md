# CppTools 🚀

<p align="center">
  <img src="./Img/CppToolsLogo.webp" alt="CppTools">
</p>
CppTools is a powerful C++ library designed to simplify your development process and enhance your C++ projects. 💻 With a collection of useful utilities and open-source libraries, CppTools offers a seamless experience for all C++ developers.

# Features 🛠️

- 🏭 Easy-to-use utilities to accelerate your C++ development.

- 📚 A [tutorial](Docs/tutorial/index.md) with one chapter per module and examples that are built and run as tests.

- 📦 CMake build: fetch a release tag straight from GitHub with `FetchContent`.

- 🔧 Bundled with essential open-source libraries for your convenience.

# Getting Started 🚀

To build and use CppTools, follow these steps:

1. Clone the repository:

    ```bash
    git clone https://github.com/AndersonPaschoalon/CppTools.
    ```

2. Build the library and run the unit tests (CMake 3.14 or newer):

    ```bash
    cd CppTools/CppTools
    ./buildAndTest.sh
    ```

    The script configures a `build/` folder, builds the static library
    (`build/libcpptools.a`) and one Unity executable per module (sources in
    `test/src/test_<Module>.cpp`), and runs them all with `ctest`. By hand:

    ```bash
    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure
    ```

    Pass `-DBUILD_SHARED_LIBS=ON` to build `libcpptools.so` instead.

3. Use CppTools in a CMake project: fetch a release tag straight from GitHub.
    No binaries are copied into your repository; CppTools is built together with
    your project, and its unit tests are left out of your build.

    ```cmake
    include(FetchContent)
    FetchContent_Declare(cpptools
        GIT_REPOSITORY https://github.com/AndersonPaschoalon/CppTools.git
        GIT_TAG        cpptools_0.2.0.0
        SOURCE_SUBDIR  CppTools)
    FetchContent_MakeAvailable(cpptools)

    target_link_libraries(your_target PRIVATE cpptools::cpptools)
    ```

    To build against a local clone instead (e.g. while changing CppTools), configure
    with `-DFETCHCONTENT_SOURCE_DIR_CPPTOOLS=/path/to/CppTools` (the repository root).

    Use the CppTools library in your code (the [tutorial](Docs/tutorial/index.md) walks through each module):

    In your source code, include "cpptools.h" to access all the necessary headers. For example:

    ```cpp
    #include "cpptools.h"

    int main() {
        std::string trimStr = "         abs     ";
        StringUtils::trim(trimStr);
        std::cout << trimStr << std::endl;
        // Output: "abs"

        return 0;
    }
    ```

# License 📜

This project is licensed under the MIT License. See the LICENSE file for details.

# Acknowledgements 🙌

CppTools wouldn't be possible without the amazing work of several open-source projects. Special thanks to:

- [rapidxml](https://rapidxml.sourceforge.net) - Fast XML parsing library.
- [Plog library](https://github.com/SergiusTheBest/plog) - A lightweight and flexible logging library.
- [Unity](http://www.throwtheswitch.org/unity) - A simple unit testing framework for C.
- [Wild logging](https://github.com/WildCoastSolutions/Logging) - A flexible C++ logging library.

A big thanks to the developers of these projects for their hard work and contributions to the open-source community!

# Let's Collaborate 🤝

CppTools is an open-source project, and we welcome your contributions and feedback. If you have ideas, bug reports, or want to add new features, feel free to create an issue or submit a pull request.

Happy Coding! 😄

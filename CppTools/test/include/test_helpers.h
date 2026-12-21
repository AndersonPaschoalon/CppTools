#ifndef __CPPTOOLS_TEST_HELPERS_H__
#define __CPPTOOLS_TEST_HELPERS_H__ 1

// Shared helpers for the CppTools unit tests (Unity).
//
// Every test executable covers one module and defines its own setUp() and
// tearDown(). Tests that touch the file system work inside a fresh temporary
// directory (TempDir), so they never depend on the working directory, never
// leave files behind and never see each other's files.

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <ftw.h>
#include <unistd.h>

#include "unity/unity.h"

namespace test_helpers
{

/// Temporary directory, created by create() and deleted (recursively) by remove().
class TempDir
{
public:
    void create()
    {
        char tmpl[] = "/tmp/cpptools_test_XXXXXX";
        const char* dir = mkdtemp(tmpl);
        TEST_ASSERT_NOT_NULL_MESSAGE(dir, "could not create a temporary directory");
        m_path = dir;
    }

    void remove()
    {
        if (!m_path.empty())
        {
            nftw(m_path.c_str(), removeEntry, 16, FTW_DEPTH | FTW_PHYS);
            m_path.clear();
        }
    }

    /// Absolute path of a file inside the directory.
    std::string file(const std::string& name) const
    {
        return m_path + "/" + name;
    }

    const std::string& path() const { return m_path; }

private:
    std::string m_path;

    static int removeEntry(const char* p, const struct stat*, int, struct FTW*)
    {
        return ::remove(p);
    }
};

inline void writeTextFile(const std::string& path, const std::string& content)
{
    std::ofstream out(path.c_str(), std::ios::binary);
    TEST_ASSERT_TRUE_MESSAGE(out.is_open(), "could not write the test fixture file");
    out << content;
}

inline std::string readTextFile(const std::string& path)
{
    std::ifstream in(path.c_str(), std::ios::binary);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

/// Redirects std::cout into a buffer while alive.
class CoutCapture
{
public:
    CoutCapture() : m_old(std::cout.rdbuf(m_buffer.rdbuf())) {}
    ~CoutCapture() { std::cout.rdbuf(m_old); }
    std::string str() const { return m_buffer.str(); }

private:
    std::stringstream m_buffer;
    std::streambuf* m_old;
};

inline std::string join(const std::vector<std::string>& v)
{
    std::string s = "{";
    for (size_t i = 0; i < v.size(); ++i)
    {
        s += (i ? ", \"" : "\"") + v[i] + "\"";
    }
    return s + "}";
}

/// Fails with both vectors in the message when they differ.
inline void assertStringVectorEqual(const std::vector<std::string>& expected,
                                    const std::vector<std::string>& actual,
                                    int line)
{
    if (expected != actual)
    {
        std::string msg = "expected " + join(expected) + " but was " + join(actual);
        UNITY_TEST_FAIL(line, msg.c_str());
    }
}

} // namespace test_helpers

#define ASSERT_STRING_VECTOR(expected, actual) \
    test_helpers::assertStringVectorEqual((expected), (actual), __LINE__)

#endif // __CPPTOOLS_TEST_HELPERS_H__

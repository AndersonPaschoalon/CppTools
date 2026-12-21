#include <string>

#include "test_helpers.h"
#include "utils/OSUtils.h"

static test_helpers::TempDir tmp;

void setUp(void) { tmp.create(); }
void tearDown(void) { tmp.remove(); }

//
// fileExists
//

void test_fileExists_existingFile_isTrue(void)
{
    std::string path = tmp.file("a.txt");
    test_helpers::writeTextFile(path, "x");

    TEST_ASSERT_TRUE(OSUtils::fileExists(path.c_str()));
}

void test_fileExists_missingFile_isFalse(void)
{
    TEST_ASSERT_FALSE(OSUtils::fileExists(tmp.file("missing.txt").c_str()));
}

//
// deleteFileIfExists
//

void test_deleteFileIfExists_existingFile_deletesItAndReturnsTrue(void)
{
    std::string path = tmp.file("a.txt");
    test_helpers::writeTextFile(path, "x");

    TEST_ASSERT_TRUE(OSUtils::deleteFileIfExists(path.c_str()));

    TEST_ASSERT_FALSE(OSUtils::fileExists(path.c_str()));
}

void test_deleteFileIfExists_missingFile_returnsTrue(void)
{
    TEST_ASSERT_TRUE(OSUtils::deleteFileIfExists(tmp.file("missing.txt").c_str()));
}

//
// appendToFile
//

void test_appendToFile_missingFile_createsIt(void)
{
    std::string path = tmp.file("log.txt");

    TEST_ASSERT_TRUE(OSUtils::appendToFile(path, "first\n"));

    TEST_ASSERT_EQUAL_STRING("first\n", test_helpers::readTextFile(path).c_str());
}

void test_appendToFile_existingFile_appendsToTheEnd(void)
{
    std::string path = tmp.file("log.txt");
    test_helpers::writeTextFile(path, "first\n");

    TEST_ASSERT_TRUE(OSUtils::appendToFile(path, "second\n"));

    TEST_ASSERT_EQUAL_STRING("first\nsecond\n", test_helpers::readTextFile(path).c_str());
}

void test_appendToFile_missingDirectory_returnsFalse(void)
{
    TEST_ASSERT_FALSE(OSUtils::appendToFile(tmp.file("no_dir/log.txt"), "x"));
}

//
// getFileName
//

void test_getFileName_unixPath_returnsLastComponent(void)
{
    TEST_ASSERT_EQUAL_STRING("file.tar.gz", OSUtils::getFileName("/a/b/file.tar.gz", false).c_str());
}

void test_getFileName_windowsPath_returnsLastComponent(void)
{
    TEST_ASSERT_EQUAL_STRING("file.txt", OSUtils::getFileName("C:\\dir\\file.txt", false).c_str());
}

void test_getFileName_removeExtension_removesOnlyLastExtension(void)
{
    TEST_ASSERT_EQUAL_STRING("file.tar", OSUtils::getFileName("/a/b/file.tar.gz", true).c_str());
}

void test_getFileName_noDirectory_returnsInput(void)
{
    TEST_ASSERT_EQUAL_STRING("name", OSUtils::getFileName("name", true).c_str());
}

void test_getFileName_dotInDirectoryOnly_keepsFileName(void)
{
    TEST_ASSERT_EQUAL_STRING("file", OSUtils::getFileName("/a.d/file", true).c_str());
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_fileExists_existingFile_isTrue);
    RUN_TEST(test_fileExists_missingFile_isFalse);

    RUN_TEST(test_deleteFileIfExists_existingFile_deletesItAndReturnsTrue);
    RUN_TEST(test_deleteFileIfExists_missingFile_returnsTrue);

    RUN_TEST(test_appendToFile_missingFile_createsIt);
    RUN_TEST(test_appendToFile_existingFile_appendsToTheEnd);
    RUN_TEST(test_appendToFile_missingDirectory_returnsFalse);

    RUN_TEST(test_getFileName_unixPath_returnsLastComponent);
    RUN_TEST(test_getFileName_windowsPath_returnsLastComponent);
    RUN_TEST(test_getFileName_removeExtension_removesOnlyLastExtension);
    RUN_TEST(test_getFileName_noDirectory_returnsInput);
    RUN_TEST(test_getFileName_dotInDirectoryOnly_keepsFileName);

    return UNITY_END();
}

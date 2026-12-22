#include <string>
#include <vector>

#include "test_helpers.h"
#include "csv/CsvParser.h"

typedef std::vector<std::string> StrVec;

static test_helpers::TempDir tmp;

static const char SAMPLE_CSV[] =
    "#Name,   Sex, Age, Height (in), Weight (lbs)\n"
    "Alice,   F,   25,  65,          140\n"
    "Bob,     M,   30,  72,          180\n"
    "Charlie, M,   35,  68,          160\n"
    "Diana,   F,   28,  62,          120\n";

/// Writes `content` to a file in the temp dir and returns its path.
static std::string fixture(const std::string& content, const std::string& name = "input.csv")
{
    std::string path = tmp.file(name);
    test_helpers::writeTextFile(path, content);
    return path;
}

/// Loads `content` into `parser`, failing the test if load() fails.
static void loadFrom(CsvParser& parser, const std::string& content)
{
    TEST_ASSERT_EQUAL_INT(0, parser.load(fixture(content).c_str()));
}

void setUp(void) { tmp.create(); }
void tearDown(void) { tmp.remove(); }

//
// load: header
//

void test_load_markedHeader_isRegisteredWithoutMarkerAndTrimmed(void)
{
    CsvParser parser;

    loadFrom(parser, SAMPLE_CSV);

    ASSERT_STRING_VECTOR((StrVec{"Name", "Sex", "Age", "Height (in)", "Weight (lbs)"}), parser.getHeaders());
}

void test_load_markedHeader_isNotPartOfTheData(void)
{
    CsvParser parser;
    int nRows = 0, nCols = 0;

    loadFrom(parser, SAMPLE_CSV);
    parser.getSize(nRows, nCols);

    TEST_ASSERT_EQUAL_INT(4, nRows);
    TEST_ASSERT_EQUAL_STRING("Alice", parser.get(0, 0).c_str());
}

void test_load_markerFollowedBySpace_isTrimmedFromFirstLabel(void)
{
    CsvParser parser;

    loadFrom(parser, "# a , b\n1,2\n");

    ASSERT_STRING_VECTOR((StrVec{"a", "b"}), parser.getHeaders());
}

void test_load_unmarkedFirstLine_isData(void)
{
    CsvParser parser;

    loadFrom(parser, "a,b\n1,2\n");

    TEST_ASSERT_TRUE(parser.getHeaders().empty());
    ASSERT_STRING_VECTOR((StrVec{"a", "b"}), parser.getLine(0));
}

//
// load: fields
//

void test_load_trimsEveryField(void)
{
    CsvParser parser;

    loadFrom(parser, "  x  ,\ty\t\n");

    ASSERT_STRING_VECTOR((StrVec{"x", "y"}), parser.getLine(0));
}

void test_load_keepsEmptyFields(void)
{
    // Regression: strtok() merged consecutive commas, shifting the columns.
    CsvParser parser;

    loadFrom(parser, "#a,b,c\n1,,3\n,2,\n");

    ASSERT_STRING_VECTOR((StrVec{"1", "", "3"}), parser.getLine(0));
    ASSERT_STRING_VECTOR((StrVec{"", "2", ""}), parser.getLine(1));
}

void test_load_crlfLineEndings_areRemoved(void)
{
    CsvParser parser;

    loadFrom(parser, "#a,b\r\n1,2\r\n");

    ASSERT_STRING_VECTOR((StrVec{"a", "b"}), parser.getHeaders());
    ASSERT_STRING_VECTOR((StrVec{"1", "2"}), parser.getLine(0));
}

void test_load_lineLongerThan1024Chars_isOneRow(void)
{
    // Regression: a fixed 1024-byte buffer split long lines into two rows.
    std::string longField(3000, 'x');
    CsvParser parser;
    int nRows = 0, nCols = 0;

    loadFrom(parser, longField + ",end\n");
    parser.getSize(nRows, nCols);

    TEST_ASSERT_EQUAL_INT(1, nRows);
    TEST_ASSERT_EQUAL_STRING(longField.c_str(), parser.get(0, 0).c_str());
    TEST_ASSERT_EQUAL_STRING("end", parser.get(0, 1).c_str());
}

void test_load_lastLineWithoutNewline_isRead(void)
{
    CsvParser parser;

    loadFrom(parser, "#a\n1\n2");

    TEST_ASSERT_EQUAL_STRING("2", parser.get(1, 0).c_str());
}

//
// load: edge cases and errors
//

void test_load_emptyFile_succeedsWithNoData(void)
{
    CsvParser parser;
    int nRows = -1, nCols = -1;

    loadFrom(parser, "");
    parser.getSize(nRows, nCols);

    TEST_ASSERT_EQUAL_INT(0, nRows);
    TEST_ASSERT_EQUAL_INT(0, nCols);
}

void test_load_blankFirstLine_doesNotCrashAndIsNotHeader(void)
{
    // Regression: data[0][0] was read even when the first row was empty.
    CsvParser parser;

    loadFrom(parser, "\n#a,b\n");

    TEST_ASSERT_TRUE(parser.getHeaders().empty());
}

void test_load_missingFile_returnsMinusOne(void)
{
    CsvParser parser;

    TEST_ASSERT_EQUAL_INT(-1, parser.load(tmp.file("does_not_exist.csv").c_str()));
}

void test_load_missingFile_keepsPreviousContent(void)
{
    CsvParser parser;
    loadFrom(parser, "#a\n1\n");

    parser.load(tmp.file("does_not_exist.csv").c_str());

    ASSERT_STRING_VECTOR((StrVec{"a"}), parser.getHeaders());
    TEST_ASSERT_EQUAL_STRING("1", parser.get(0, 0).c_str());
}

void test_load_calledTwice_replacesHeadersAndData(void)
{
    CsvParser parser;
    int nRows = 0, nCols = 0;
    loadFrom(parser, "#a,b\n1,2\n3,4\n");

    TEST_ASSERT_EQUAL_INT(0, parser.load(fixture("x\ny\n", "second.csv").c_str()));
    parser.getSize(nRows, nCols);

    TEST_ASSERT_TRUE(parser.getHeaders().empty());
    TEST_ASSERT_EQUAL_INT(2, nRows);
    TEST_ASSERT_EQUAL_STRING("x", parser.get(0, 0).c_str());
}

void test_load_calledTwice_rewindsGetNextLine(void)
{
    CsvParser parser;
    StrVec line;
    loadFrom(parser, "1\n2\n");
    while (parser.getNextLine(line)) {}

    TEST_ASSERT_EQUAL_INT(0, parser.load(fixture("3\n", "second.csv").c_str()));

    TEST_ASSERT_TRUE(parser.getNextLine(line));
    ASSERT_STRING_VECTOR((StrVec{"3"}), line);
}

//
// accessors
//

void test_get_returnsValueAtRowAndColumn(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    TEST_ASSERT_EQUAL_STRING("M", parser.get(2, 1).c_str());
    TEST_ASSERT_EQUAL_STRING("120", parser.get(3, 4).c_str());
}

void test_get_outOfRange_returnsEmptyString(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    TEST_ASSERT_EQUAL_STRING("", parser.get(-1, 0).c_str());
    TEST_ASSERT_EQUAL_STRING("", parser.get(4, 0).c_str());
    TEST_ASSERT_EQUAL_STRING("", parser.get(0, 5).c_str());
}

void test_getColumnByLabel_returnsColumnValues(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    ASSERT_STRING_VECTOR((StrVec{"25", "30", "35", "28"}), parser.getColumn(std::string("Age")));
}

void test_getColumnByLabel_unknownLabel_returnsEmpty(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    TEST_ASSERT_TRUE(parser.getColumn(std::string("Nope")).empty());
}

void test_getColumnByNumber_returnsColumnValues(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    ASSERT_STRING_VECTOR((StrVec{"140", "180", "160", "120"}), parser.getColumn(4));
}

void test_getColumnByNumber_outOfRange_returnsEmpty(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    TEST_ASSERT_TRUE(parser.getColumn(5).empty());
    TEST_ASSERT_TRUE(parser.getColumn(-1).empty());
}

void test_getLabel_returnsHeaderLabel(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    TEST_ASSERT_EQUAL_STRING("Height (in)", parser.getLabel(3).c_str());
}

void test_getLabel_outOfRange_returnsEmptyString(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    TEST_ASSERT_EQUAL_STRING("", parser.getLabel(5).c_str());
}

void test_getLine_returnsRow(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    ASSERT_STRING_VECTOR((StrVec{"Bob", "M", "30", "72", "180"}), parser.getLine(1));
}

void test_getLine_outOfRange_returnsEmpty(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    TEST_ASSERT_TRUE(parser.getLine(4).empty());
}

void test_pos_returnsIndexOfLabel(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    TEST_ASSERT_EQUAL_UINT64(0, parser.pos("Name"));
    TEST_ASSERT_EQUAL_UINT64(4, parser.pos("Weight (lbs)"));
}

void test_pos_unknownLabel_returnsNotFound(void)
{
    CsvParser parser;
    loadFrom(parser, SAMPLE_CSV);

    TEST_ASSERT_TRUE(parser.pos("Nope") == CsvParser::NOT_FOUND);
}

void test_toString_joinsHeaders(void)
{
    CsvParser parser;
    loadFrom(parser, "#a,b\n");

    TEST_ASSERT_EQUAL_STRING("a, b", parser.toString().c_str());
}

void test_getSize_withoutHeader_usesFirstRowWidth(void)
{
    CsvParser parser;
    int nRows = 0, nCols = 0;
    loadFrom(parser, "1,2,3\n4,5,6\n");

    parser.getSize(nRows, nCols);

    TEST_ASSERT_EQUAL_INT(2, nRows);
    TEST_ASSERT_EQUAL_INT(3, nCols);
}

//
// getNextLine
//

void test_getNextLine_iteratesRowsInOrderThenReturnsFalse(void)
{
    CsvParser parser;
    StrVec line;
    loadFrom(parser, "#h\n1\n2\n");

    TEST_ASSERT_TRUE(parser.getNextLine(line));
    ASSERT_STRING_VECTOR((StrVec{"1"}), line);
    TEST_ASSERT_TRUE(parser.getNextLine(line));
    ASSERT_STRING_VECTOR((StrVec{"2"}), line);
    TEST_ASSERT_FALSE(parser.getNextLine(line));
}

void test_getNextLine_skipsBlankLines(void)
{
    CsvParser parser;
    StrVec line;
    loadFrom(parser, "1\n\n   \n2\n");

    TEST_ASSERT_TRUE(parser.getNextLine(line));
    TEST_ASSERT_TRUE(parser.getNextLine(line));
    ASSERT_STRING_VECTOR((StrVec{"2"}), line);
    TEST_ASSERT_FALSE(parser.getNextLine(line));
}

void test_getNextLine_afterClearAndAppend_startsFromFirstRow(void)
{
    // Regression: clear() did not rewind the cursor.
    CsvParser parser;
    StrVec line;
    loadFrom(parser, "1\n2\n");
    while (parser.getNextLine(line)) {}

    parser.clear();
    parser.appendLine({"new"});

    TEST_ASSERT_TRUE(parser.getNextLine(line));
    ASSERT_STRING_VECTOR((StrVec{"new"}), line);
}

//
// clear / setHeaders / appendLine
//

void test_clear_removesDataButKeepsHeaders(void)
{
    CsvParser parser;
    int nRows = -1, nCols = -1;
    loadFrom(parser, SAMPLE_CSV);

    parser.clear();
    parser.getSize(nRows, nCols);

    TEST_ASSERT_EQUAL_INT(0, nRows);
    TEST_ASSERT_EQUAL_UINT64(5, parser.getHeaders().size());
}

void test_setHeaders_padsShortRowsAndTruncatesLongRows(void)
{
    CsvParser parser;
    loadFrom(parser, "1\n1,2,3\n");

    parser.setHeaders({"a", "b"});

    ASSERT_STRING_VECTOR((StrVec{"1", ""}), parser.getLine(0));
    ASSERT_STRING_VECTOR((StrVec{"1", "2"}), parser.getLine(1));
}

void test_appendLine_padsToHeaderSize(void)
{
    CsvParser parser;
    parser.setHeaders({"a", "b", "c"});

    parser.appendLine({"1"});

    ASSERT_STRING_VECTOR((StrVec{"1", "", ""}), parser.getLine(0));
}

//
// save
//

void test_save_writesMarkedHeaderAndRows(void)
{
    CsvParser parser;
    parser.setHeaders({"Name", "Age"});
    parser.appendLine({"Alice", "25"});
    parser.appendLine({"Bob", "30"});
    std::string path = tmp.file("out.csv");

    TEST_ASSERT_EQUAL_INT(0, parser.save(path.c_str()));

    TEST_ASSERT_EQUAL_STRING("#Name,Age\nAlice,25\nBob,30\n", test_helpers::readTextFile(path).c_str());
}

void test_save_withoutExtension_appendsCsv(void)
{
    CsvParser parser;
    parser.appendLine({"1"});

    TEST_ASSERT_EQUAL_INT(0, parser.save(tmp.file("out").c_str()));

    TEST_ASSERT_EQUAL_STRING("1\n", test_helpers::readTextFile(tmp.file("out.csv")).c_str());
}

void test_save_unwritablePath_returnsMinusOne(void)
{
    CsvParser parser;

    TEST_ASSERT_EQUAL_INT(-1, parser.save(tmp.file("missing_dir/out.csv").c_str()));
}

void test_save_veryLongFileName_doesNotOverflow(void)
{
    // Regression: the name was copied into a fixed char[1024] buffer.
    CsvParser parser;
    std::string longName = tmp.file(std::string(2000, 'n'));

    // The OS rejects the name (too long); save() must just fail cleanly.
    TEST_ASSERT_EQUAL_INT(-1, parser.save(longName.c_str()));
}

void test_saveThenLoad_roundTripsHeadersAndData(void)
{
    CsvParser original;
    original.setHeaders({"x", "y"});
    original.appendLine({"1", ""});
    original.appendLine({"3", "4"});
    std::string path = tmp.file("roundtrip.csv");
    TEST_ASSERT_EQUAL_INT(0, original.save(path.c_str()));

    CsvParser loaded;
    TEST_ASSERT_EQUAL_INT(0, loaded.load(path.c_str()));

    ASSERT_STRING_VECTOR(original.getHeaders(), loaded.getHeaders());
    ASSERT_STRING_VECTOR(original.getLine(0), loaded.getLine(0));
    ASSERT_STRING_VECTOR(original.getLine(1), loaded.getLine(1));
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_load_markedHeader_isRegisteredWithoutMarkerAndTrimmed);
    RUN_TEST(test_load_markedHeader_isNotPartOfTheData);
    RUN_TEST(test_load_markerFollowedBySpace_isTrimmedFromFirstLabel);
    RUN_TEST(test_load_unmarkedFirstLine_isData);

    RUN_TEST(test_load_trimsEveryField);
    RUN_TEST(test_load_keepsEmptyFields);
    RUN_TEST(test_load_crlfLineEndings_areRemoved);
    RUN_TEST(test_load_lineLongerThan1024Chars_isOneRow);
    RUN_TEST(test_load_lastLineWithoutNewline_isRead);

    RUN_TEST(test_load_emptyFile_succeedsWithNoData);
    RUN_TEST(test_load_blankFirstLine_doesNotCrashAndIsNotHeader);
    RUN_TEST(test_load_missingFile_returnsMinusOne);
    RUN_TEST(test_load_missingFile_keepsPreviousContent);
    RUN_TEST(test_load_calledTwice_replacesHeadersAndData);
    RUN_TEST(test_load_calledTwice_rewindsGetNextLine);

    RUN_TEST(test_get_returnsValueAtRowAndColumn);
    RUN_TEST(test_get_outOfRange_returnsEmptyString);
    RUN_TEST(test_getColumnByLabel_returnsColumnValues);
    RUN_TEST(test_getColumnByLabel_unknownLabel_returnsEmpty);
    RUN_TEST(test_getColumnByNumber_returnsColumnValues);
    RUN_TEST(test_getColumnByNumber_outOfRange_returnsEmpty);
    RUN_TEST(test_getLabel_returnsHeaderLabel);
    RUN_TEST(test_getLabel_outOfRange_returnsEmptyString);
    RUN_TEST(test_getLine_returnsRow);
    RUN_TEST(test_getLine_outOfRange_returnsEmpty);
    RUN_TEST(test_pos_returnsIndexOfLabel);
    RUN_TEST(test_pos_unknownLabel_returnsNotFound);
    RUN_TEST(test_toString_joinsHeaders);
    RUN_TEST(test_getSize_withoutHeader_usesFirstRowWidth);

    RUN_TEST(test_getNextLine_iteratesRowsInOrderThenReturnsFalse);
    RUN_TEST(test_getNextLine_skipsBlankLines);
    RUN_TEST(test_getNextLine_afterClearAndAppend_startsFromFirstRow);

    RUN_TEST(test_clear_removesDataButKeepsHeaders);
    RUN_TEST(test_setHeaders_padsShortRowsAndTruncatesLongRows);
    RUN_TEST(test_appendLine_padsToHeaderSize);

    RUN_TEST(test_save_writesMarkedHeaderAndRows);
    RUN_TEST(test_save_withoutExtension_appendsCsv);
    RUN_TEST(test_save_unwritablePath_returnsMinusOne);
    RUN_TEST(test_save_veryLongFileName_doesNotOverflow);
    RUN_TEST(test_saveThenLoad_roundTripsHeadersAndData);

    return UNITY_END();
}

#ifndef __CSV_PARSER_H__
#define __CSV_PARSER_H__ 1

#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include "../utils/StringUtils.h"

/// @brief Minimal comma-separated file reader/writer.
///
/// File format:
///  - Fields are separated by commas and trimmed. Empty fields are kept, so
///    "a,,b" has three columns. Quoting/escaping is NOT supported.
///  - The header is optional and must be marked: the first line is taken as
///    the header only if it starts with '#' (e.g. "# Name, Age"). The marker
///    is removed and every label is trimmed. An unmarked first line is data.
///  - save() writes the header in the same marked format, so a saved file
///    loads back with the same headers and data.
class CsvParser
{
public:

    /// @brief Value returned by pos() when the label does not exist.
    static const size_t NOT_FOUND = static_cast<size_t>(-1);

    CsvParser();

    ~CsvParser();

    /// @brief Header labels joined by ", ".
    std::string toString();

    /// @brief Load a CSV file, replacing any previously loaded headers and
    /// data and rewinding the getNextLine() cursor.
    /// @return 0 on success, -1 if the file cannot be opened (in which case
    /// the current content is left untouched).
    int load(const char* csv_file);

    /// @brief Save headers (marked with '#') and data. Appends ".csv" to the
    /// file name if it does not already end with it.
    /// @return 0 on success, -1 if the file cannot be opened.
    int save(const char *fileName);

    /// @brief Number of data rows, and number of columns (header size, or the
    /// size of the first row when there is no header).
    void getSize(int& nRows, int& nCols);

    /// @brief Iterate over the data rows, skipping empty lines.
    /// @return false when there are no more rows.
    bool getNextLine(std::vector<std::string>& nextLine);

    std::vector<std::string> getHeaders();

    /// @brief Column index of a header label, or NOT_FOUND.
    size_t pos(const char* label);

    /// @brief Value at (row, column) of the data, or "" if out of range.
    std::string get(int row, int column);

    std::vector<std::string> getColumn(std::string label);

    std::string getLabel(int colNumber);

    std::vector<std::string> getLine(int lineNumber);

    std::vector<std::string> getColumn(int colNumber);

    /// @brief Delete all the loaded data (but not the headers) and rewind
    /// the getNextLine() cursor.
    void clear();

    /// @brief Change the header values.
    /// Regularize data according to the number of labels in the header
    /// (short rows are padded with "", long rows are truncated).
    /// @param newHeaders
    void setHeaders(std::vector<std::string> newHeaders);

    /// @brief Append a new line to the data (padded with "" up to the
    /// header size).
    /// @param newLine
    void appendLine(std::vector<std::string> newLine);



private:

    std::vector<std::vector<std::string>> data;
    std::vector<std::string> headers_names;
    size_t lineCounter;

    static std::vector<std::string> splitLine(const std::string& line);

};


#endif // __CSV_PARSER_H__

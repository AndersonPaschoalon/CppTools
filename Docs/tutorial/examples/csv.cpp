// Tutorial: csv (CsvParser).
#include <iostream>
#include <string>
#include <vector>

#include "cpptools.h"

int main()
{
    // Build a table in memory and save it. save() writes the header line
    // marked with '#', and appends ".csv" if the name lacks it.
    CsvParser writer;
    writer.setHeaders({"user", "packets", "bytes"});
    writer.appendLine({"10.0.0.1:443", "120", "98000"});
    writer.appendLine({"10.0.0.2:80", "15", "4200"});
    writer.appendLine({"10.0.0.3:22"});  // short rows are padded with ""
    writer.save("tutorial_users");       // -> tutorial_users.csv

    // Load it back. The first line is the header only when it starts with '#'.
    CsvParser reader;
    if (reader.load("tutorial_users.csv") != 0)
    {
        std::cerr << "could not open the file\n";
        return 1;
    }
    int rows = 0, cols = 0;
    reader.getSize(rows, cols);
    std::cout << rows << " rows x " << cols << " columns: " << reader.toString() << "\n";

    // Read row by row, finding each column by its label.
    size_t user = reader.pos("user");
    size_t packets = reader.pos("packets");
    if (user == CsvParser::NOT_FOUND || packets == CsvParser::NOT_FOUND)
    {
        std::cerr << "unexpected header\n";
        return 1;
    }
    std::vector<std::string> line;
    while (reader.getNextLine(line))
    {
        std::cout << line[user] << " sent " << (line[packets].empty() ? "?" : line[packets]) << " packets\n";
    }

    // Or take a whole column, or a single cell.
    std::vector<std::string> bytes = reader.getColumn("bytes");
    std::cout << "bytes: " << VectorUtils::toCsv(bytes) << "\n";
    std::cout << "cell (1, 0): " << reader.get(1, 0) << "\n";

    OSUtils::deleteFileIfExists("tutorial_users.csv");
    return 0;
}

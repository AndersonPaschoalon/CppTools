# CSV files: CsvParser

[Back to the index](index.md)

`CsvParser` reads a whole CSV file into memory and lets us access it by row,
by column label or by cell. It also builds a table in memory and saves it.

The file format is deliberately simple:

- fields are separated by commas and trimmed; empty fields are kept;
  quoting and escaping are **not** supported;
- the header is optional and **marked with `#`**: the first line is taken
  as the header only when it starts with `#` (for example
  `#user,packets,bytes`). Without the mark, the first line is data, and
  `pos()` finds no label;
- `save()` writes the header with the mark, so a saved file loads back with
  the same header.

The methods we use most:

- `load(file)` returns 0 on success (and replaces anything loaded before);
- `pos(label)` gives the column index of a label, or `CsvParser::NOT_FOUND`;
  always check it before indexing a row;
- `getNextLine(row)` iterates over the data rows, returning false at the end;
- `getColumn(label)`, `get(row, column)` and `getSize(rows, cols)` give
  random access;
- `setHeaders(labels)`, `appendLine(row)` and `save(name)` build and write a
  table.

## Example

```cpp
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
```

Output:

```
3 rows x 3 columns: user, packets, bytes
10.0.0.1:443 sent 120 packets
10.0.0.2:80 sent 15 packets
10.0.0.3:22 sent ? packets
bytes: 98000,4200,
cell (1, 0): 10.0.0.2:80
```

Note the last row: it was appended with a single field, so the parser padded
it with empty strings up to the header size.

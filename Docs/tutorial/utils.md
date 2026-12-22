# Utilities: StringUtils, VectorUtils, OSUtils

[Back to the index](index.md)

Three classes of static helpers cover the small chores of almost every
program: cleaning up text, turning lists into strings and back, and
touching files.

## StringUtils

The methods come in two flavors. Those that take a `std::string&` change
the string **in place** (`trim`, `toLower`, `toUpper`); those whose name
ends in `Copy` take a `const char*` and **return** a new string
(`trimCopy`, `toLowerCopy`, ...). `startsWith` and `endsWith` answer the
usual prefix and suffix questions, and `toBool` reads a flag: only `"true"`
and `"1"` are true, in any letter case.

## VectorUtils

`toVec` splits a separated string into a vector, keeping empty fields
(`"a,,b"` gives three fields). `toCsv` does the opposite for a vector of any
printable type. For deduplication there are two methods, and the choice
matters:

- `removeDuplicates` keeps the **first occurrence** of each value, in the
  original order;
- `sortAndRemoveDuplicates` returns the values **sorted**, which is what we
  want when the vector is really a set and the output must be deterministic.

## OSUtils

`getFileName` extracts the file name from a path, optionally without the
extension; `appendToFile` creates or extends a file; `fileExists` and
`deleteFileIfExists` do what their names say.

## Example

```cpp
// Tutorial: utils (StringUtils, VectorUtils, OSUtils).
#include <iostream>
#include <string>
#include <vector>

#include "cpptools.h"

int main()
{
    // --- StringUtils: clean up and inspect text read from users or files.
    std::string field = "   Content-Type  ";
    StringUtils::trim(field);                    // in place: "Content-Type"
    StringUtils::toLower(field);                 // in place: "content-type"
    std::cout << "[" << field << "]\n";

    std::string upper = StringUtils::toUpperCopy("pcap"); // copy: "PCAP"
    std::cout << upper << "\n";

    std::cout << std::boolalpha
              << StringUtils::startsWith("eth0", "eth") << " "        // true
              << StringUtils::endsWith("trace.pcap", ".pcap") << " "  // true
              << StringUtils::toBool("TRUE") << "\n";                 // true (only "true" and "1", any case)
    std::cout << StringUtils::toHexString(255u) << "\n";              // "FF"

    // --- VectorUtils: split, join and deduplicate lists of strings.
    std::vector<std::string> hosts;
    VectorUtils::toVec("10.0.0.2,10.0.0.1,10.0.0.2", hosts);          // split on ','
    std::cout << hosts.size() << " hosts\n";                          // 3

    std::vector<std::string> firstSeen = VectorUtils::removeDuplicates(hosts);
    std::vector<std::string> sorted = VectorUtils::sortAndRemoveDuplicates(hosts);
    std::cout << VectorUtils::toCsv(firstSeen) << "\n";               // 10.0.0.2,10.0.0.1
    std::cout << VectorUtils::toCsv(sorted, ';') << "\n";             // 10.0.0.1;10.0.0.2

    std::vector<double> rates = {0.5, 1.25, 2};
    std::cout << VectorUtils::toCsv(rates) << "\n";                   // 0.5,1.25,2

    // --- OSUtils: small file-system helpers.
    std::cout << OSUtils::getFileName("/data/captures/lan.pcap", true) << "\n"; // "lan"

    const char* report = "tutorial_utils.txt";
    OSUtils::deleteFileIfExists(report);
    OSUtils::appendToFile(report, "first line\n");   // creates the file
    OSUtils::appendToFile(report, "second line\n");  // appends
    std::cout << std::boolalpha << OSUtils::fileExists(report) << "\n"; // true
    OSUtils::deleteFileIfExists(report);

    return 0;
}
```

Output:

```
[content-type]
PCAP
true true true
FF
3 hosts
10.0.0.2,10.0.0.1
10.0.0.1;10.0.0.2
0.5,1.25,2
lan
true
```

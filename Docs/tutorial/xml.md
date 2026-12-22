# XML: rapidxml

[Back to the index](index.md)

CppTools bundles [rapidxml](https://rapidxml.sourceforge.net), a fast,
header-only XML parser that builds a DOM tree. Two of its design choices
shape how we use it:

- **it parses in place**: node names and values point into the text we
  give to `parse()`, which it modifies. The buffer must be writable and must
  outlive the document. `rapidxml::file<>` loads a file into such a buffer;
- **it does not copy strings when we build a document**: a string we
  attach must outlive the document, unless we first copy it into the
  document's memory with `allocate_string()`.

Navigation uses `first_node(name)`, `next_sibling(name)` and
`first_attribute(name)` (the name is optional), and the node's `name()` and
`value()`. `rapidxml::print` writes a document back as text, indented by
default. Malformed input makes `parse()` throw `rapidxml::parse_error`.

## Example

```cpp
// Tutorial: xml (rapidxml).
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

#include "cpptools.h"

int main()
{
    // rapidxml parses IN PLACE: the text must stay alive (and writable) as
    // long as the document is used. rapidxml::file<> loads a file into such
    // a buffer.
    {
        std::ofstream out("tutorial_config.xml");
        out << "<config version=\"2\">"
               "<interface name=\"eth0\" mtu=\"1500\"/>"
               "<interface name=\"eth1\" mtu=\"9000\"/>"
               "<output>traffic.pcap</output>"
               "</config>";
    }
    rapidxml::file<> xmlFile("tutorial_config.xml");
    rapidxml::xml_document<> doc;
    doc.parse<0>(xmlFile.data());  // throws rapidxml::parse_error on malformed input

    // Navigate: first_node / next_sibling, first_attribute.
    rapidxml::xml_node<>* config = doc.first_node("config");
    std::cout << "version " << config->first_attribute("version")->value() << "\n";
    for (rapidxml::xml_node<>* itf = config->first_node("interface"); itf; itf = itf->next_sibling("interface"))
    {
        std::cout << itf->first_attribute("name")->value() << " mtu "
                  << itf->first_attribute("mtu")->value() << "\n";
    }
    std::cout << "output: " << config->first_node("output")->value() << "\n";
    std::cout << rapidxml::count_children(config) << " children\n";  // 3

    // Build a document: strings must outlive it, so copy them into the
    // document's memory pool with allocate_string().
    rapidxml::xml_document<> report;
    rapidxml::xml_node<>* root = report.allocate_node(rapidxml::node_element, "report");
    report.append_node(root);
    std::string packets = std::to_string(1200);
    rapidxml::xml_node<>* node = report.allocate_node(rapidxml::node_element, "packets",
                                                      report.allocate_string(packets.c_str()));
    node->append_attribute(report.allocate_attribute("unit", "count"));
    root->append_node(node);

    std::string text;
    rapidxml::print(std::back_inserter(text), report, 0);  // 0 = indented
    std::cout << text;

    OSUtils::deleteFileIfExists("tutorial_config.xml");
    return 0;
}
```

Output:

```
version 2
eth0 mtu 1500
eth1 mtu 9000
output: traffic.pcap
3 children
<report>
	<packets unit="count">1200</packets>
</report>
```

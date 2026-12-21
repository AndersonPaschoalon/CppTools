// Smoke/regression tests for the bundled rapidxml (third-party, header-only).

#include <iterator>
#include <string>

#include "test_helpers.h"
#include "rapidxml/rapidxml.hpp"
#include "rapidxml/rapidxml_iterators.hpp"
#include "rapidxml/rapidxml_print.hpp"

void setUp(void) {}
void tearDown(void) {}

void test_parse_readsNodesAndAttributes(void)
{
    char text[] = "<root><item id=\"7\">value</item></root>";
    rapidxml::xml_document<> doc;

    doc.parse<0>(text);

    rapidxml::xml_node<>* item = doc.first_node("root")->first_node("item");
    TEST_ASSERT_NOT_NULL(item);
    TEST_ASSERT_EQUAL_STRING("value", item->value());
    TEST_ASSERT_EQUAL_STRING("7", item->first_attribute("id")->value());
}

void test_nodeIterator_visitsAllChildren(void)
{
    // Regression: rapidxml_iterators.hpp did not compile ("typedef typename").
    char text[] = "<root><a/><b/><c/></root>";
    rapidxml::xml_document<> doc;
    doc.parse<0>(text);
    std::string names;

    for (rapidxml::node_iterator<char> it(doc.first_node("root")), end; it != end; ++it)
    {
        names += it->name();
    }

    TEST_ASSERT_EQUAL_STRING("abc", names.c_str());
}

void test_attributeIterator_visitsAllAttributes(void)
{
    char text[] = "<n x=\"1\" y=\"2\"/>";
    rapidxml::xml_document<> doc;
    doc.parse<0>(text);
    std::string values;

    for (rapidxml::attribute_iterator<char> it(doc.first_node("n")), end; it != end; ++it)
    {
        values += it->value();
    }

    TEST_ASSERT_EQUAL_STRING("12", values.c_str());
}

void test_print_withoutIndenting_reproducesDocument(void)
{
    char text[] = "<a><b x=\"1\">hi</b></a>";
    rapidxml::xml_document<> doc;
    doc.parse<0>(text);
    std::string out;

    rapidxml::print(std::back_inserter(out), doc, rapidxml::print_no_indenting);

    TEST_ASSERT_EQUAL_STRING("<a><b x=\"1\">hi</b></a>", out.c_str());
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_parse_readsNodesAndAttributes);
    RUN_TEST(test_nodeIterator_visitsAllChildren);
    RUN_TEST(test_attributeIterator_visitsAllAttributes);
    RUN_TEST(test_print_withoutIndenting_reproducesDocument);

    return UNITY_END();
}

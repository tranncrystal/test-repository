#include <iostream>
#include <libxml/parser.h>
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./booktitles catalog.xml" << std::endl;
        return 1;
    }
    xmlDoc* doc = xmlReadFile(argv[1], NULL, 0);
    if (doc == NULL) {
        std::cout << "Could not read " << argv[1] << std::endl;
        return 1;
    }
    xmlNode* root = xmlDocGetRootElement(doc);
    for (xmlNode* book = root->children; book != NULL; book = book->next) {
        if (book->type == XML_ELEMENT_NODE) {
            for (xmlNode* child = book->children; child != NULL; child = child->next) {
                if (child->type == XML_ELEMENT_NODE &&
                    xmlStrcmp(child->name, (const xmlChar*)"title") == 0) {
                    xmlChar* text = xmlNodeGetContent(child);
                    std::cout << "Book Title: " << text << std::endl;
                    xmlFree(text);
                }
            }
        }
    }
    xmlFreeDoc(doc);
    xmlCleanupParser();
    return 0;
}

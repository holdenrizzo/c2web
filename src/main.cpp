#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <fstream>

namespace c2web {
    struct Element {
        std::string name;
        std::string content;
        std::vector<std::string> attributes;

        Element* parent = nullptr;
        std::vector<std::unique_ptr<Element>> children;

        virtual std::string Render() = 0;
        virtual ~Element() = default;
    };

    class Header {
        public:
            std::vector<std::string> head;

            Header(std::vector<std::string> src) {
                this->head = src;
            }
    };

    class Tag_P : public Element {
        public:
            Tag_P(std::string text, std::vector<std::string> attributes_) {
                name = "title";
                content = text;
                attributes = std::move(attributes_);
            }

            std::string Render() override {
                std::string attribute_string;
                for (const auto& attribute_ : attributes) {
                    attribute_string += " " + attribute_;
                }

                auto parsed = "<" + name + attribute_string + ">" + content + "</" + name + ">";
                
                return parsed;
            };
    };

    class Tag_Title : public Element {
        public:
            Tag_Title(std::string text, std::vector<std::string> attributes_) {
                name = "title";
                content = text;
                attributes = attributes_;
            }

            std::string Render() override {
                std::string attribute_string;
                for (const auto& attribute_ : attributes) {
                    attribute_string += " " + attribute_;
                }

                auto parsed = "<" + name + attribute_string + ">" + content + "</" + name + ">";

                return parsed;
            }
    };

    class DOM {
        public:
            std::vector<std::string> body;
    };

    void compile(Header head, std::vector<std::string> body) {
        std::ofstream out("build/index.html");
        if (!out.is_open()) {
            std::cerr << "err: could not open file for compilation" << std::endl;
            return;
        }

        out << "<!DOCTYPE html>\n";
        
        // <html> tag
        out << "<html>\n";

        // <head> tag
        out << "<head>\n";
        
        for (const auto& src : head.head) {
            out << src << '\n';
        };

        out << "</head>\n";

        // <body> tag
        out << "<body>\n";

        for (const auto& src : body) {
            out << src << '\n';
        };

        out << "</body>\n";
        out << "</html>\n";

        out.close();
    }
}

int main() {
    c2web::DOM document;

    c2web::Tag_Title title("Test", std::vector<std::string>{"lang='en'"});

    c2web::Header header(std::vector<std::string> {
        title.Render(),
    });

    c2web::Tag_P test("Hello world", std::vector<std::string>{"id='test'"});

    document.body = {
        test.Render()
    };

    c2web::compile(header, document.body);

    return 0;
}
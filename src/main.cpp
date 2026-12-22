#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <fstream>
#include "Element.hpp"
#include "tags/Header.hpp"
#include "tags/P.hpp"
#include "tags/Title.hpp"

namespace c2web {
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

        for (const auto& head_src : head.head) {
            out << head_src << '\n';
        };

        out << "</head>\n";

        // <body> tag
        out << "<body>\n";

        for (const auto& body_src : body) {
            out << body_src << '\n';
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

    c2web::Tag_P test("Hello world", std::vector<std::string>{"style='color:red;'"});

    document.body = {
        test.Render()
    };

    c2web::compile(header, document.body);

    return 0;
}

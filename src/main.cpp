#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Element {
    std::string name;
    std::string content;
    std::vector<std::string> attributes;

    Element* parent = nullptr;
    std::vector<std::unique_ptr<Element>> children;

    virtual void Render() = 0;
    virtual ~Element() = default;
};

class Tag_HTML : public Element {
    public:
        Tag_HTML() {
            name = "html";
        }

        void Render() override {
            std::cout << "<html>";
        }
};

class Tag_P : public Element {
    public:
        Tag_P(std::string text, std::vector<std::string> attributes_) {
            name = "p";
            content = text;
            attributes = std::move(attributes_);
        }

        void Render() override {
            std::string attribute_string;
            for (const auto& attribute_ : attributes) {
                attribute_string += " " + attribute_;
            }

            auto parsed = "<" + name + attribute_string + ">" + content + "</" + name + ">";
            std::cout << parsed << std::endl;
        };
};

class DOM {
    public:
        std::unique_ptr<Element> root;

        DOM() {
            root = std::make_unique<Tag_HTML>();
        }
};

int main() {
    DOM document;

    Tag_P test("Hello world", std::vector<std::string>{"id='test'"});
    test.Render();

    return 0;
}
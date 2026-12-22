#include "tags/Title.hpp"

namespace c2web {
    Tag_Title::Tag_Title(std::string text, std::vector<std::string> attributes_) {
        name = "title";
        content = text;
        attributes = attributes_;
    }

    std::string Tag_Title::Render() {
        std::string attribute_string;
        for (const auto& attribute_ : attributes) {
            attribute_string += " " + attribute_;
        }

        auto parsed = "<" + name + attribute_string + ">" + content + "</" + name + ">";

        return parsed;
    }
}
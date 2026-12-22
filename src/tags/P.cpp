#include "tags/P.hpp"

namespace c2web {
    Tag_P::Tag_P(std::string text, std::vector<std::string> attributes_) {
        name = "p";
        content = text;
        attributes = std::move(attributes_);
    }

    std::string Tag_P::Render() {
        std::string attribute_string;
        for (const auto& attribute_ : attributes) {
            attribute_string += " " + attribute_;
        }

        auto parsed = "<" + name + attribute_string + ">" + content + "</" + name + ">";

        return parsed;
    };
}
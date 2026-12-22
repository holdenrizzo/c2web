#pragma once
#include "Element.hpp"

namespace c2web {
    class Tag_Title : public Element {
        public:
            Tag_Title(std::string text, std::vector<std::string> attributes_);

            std::string Render() override;
    };
}
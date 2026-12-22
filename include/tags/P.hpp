#pragma once
#include "Element.hpp"

namespace c2web {
class Tag_P : public c2web::Element {
    public:
        Tag_P(std::string text, std::vector<std::string> attributes_);

        std::string Render() override;
};
}
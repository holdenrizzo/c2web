#pragma once
#include <memory>
#include <vector>
#include <string>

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
}

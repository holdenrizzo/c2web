#pragma once
#include <string>
#include <vector>

namespace c2web {
    class Header {
        public:
            std::vector<std::string> head;
            Header(std::vector<std::string> src);
    };
}
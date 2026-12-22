#include "tags/Header.hpp"
#include <utility>

namespace c2web {
    Header::Header(std::vector<std::string> src) : head(std::move(src)) {}
}
#pragma once

#pragma once
#include <string>

namespace Messerli::Data {
struct Strings {
    static inline const std::string greeting = "Hello There!\n";
    static inline auto line = std::string(40, L'-');
};

inline std::ostream& operator<<(std::ostream& os, const Strings&)
{
    os << Strings::greeting << Strings::line;
    return os;
}
}
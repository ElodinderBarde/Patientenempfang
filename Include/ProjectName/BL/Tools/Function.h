#pragma once
#include "BL/Data/Strings.h"

namespace Messerli::Tools {
struct Function {
    static void InitializeApp();

    static void StringOutput(const std::string& str);
};
}
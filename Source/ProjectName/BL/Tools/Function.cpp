#include "BL/Tools/Function.h"
#include "BL/Tools/Manager/Menu.h"

#include "Manager/ArrayManager.h"

#include <iostream>
#include <windows.h>

namespace Messerli::Tools {
void Function::InitializeApp()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Manager::UI::Menu();
}

void Function::StringOutput(const std::string& str)
{
    std::cout << str;
}
}
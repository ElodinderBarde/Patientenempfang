#pragma once
#include "ListeEl.h"
#include "Manager/ArrayManager.h"

#include <iostream>
#include <string>

namespace Messerli::Types {
class ExtListEl : public ListEl {
    std::string anam;

public:
    ExtListEl(const std::string& name, int prio, std::string anam) :
        ListEl(name, prio),
        anam(std::move(anam))
    {
    }

    const std::string& GetAnam() const override
    {
        return anam;
    }

    void Display() override
    {
        std::cout << "Patient: " << GetName() << "\nPrio: " << GetPrio() << "\nAnamnese: " << anam << '\n';
    }
};
}
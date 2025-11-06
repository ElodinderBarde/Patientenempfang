#pragma once
#include <string>
#include "Cell.h"

namespace Messerli::Types {
class ListEl;

struct NeighbourPatients {
    ListEl* before;
    ListEl* after;
    int index;
};

class ListEl : public Cell {
protected:
    std::string m_Name;
    unsigned int m_Prio;

public:
    ListEl(Cell* before, Cell* next, const std::string& name, unsigned int prio);

    ListEl(const std::string& name, unsigned int prio);

    ~ListEl() override;

    unsigned int GetPrio() const override;

    void SetPrio(unsigned int p);

    const std::string& GetName() const override;

    void SetName(std::string& n);

    [[nodiscard]] const std::string& GetAnam() const override;

    void Display() override;
};
}
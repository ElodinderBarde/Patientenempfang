#pragma once
#include "Cell.h"
#include "../Tools/Manager/Menu.h"

namespace Messerli::Types {
class PrioQueue {
    Cell* m_FirstElement;

public:
    PrioQueue() :
        m_FirstElement(nullptr)
    {
    }

    PrioQueue(const PrioQueue& rhs) :
        m_FirstElement(nullptr)
    {
        CopyAll(rhs);
    }

    ~PrioQueue()
    {
        DeleteAll();
    }

    PrioQueue& operator=(const PrioQueue& rhs)
    {
        if (this != &rhs) {
            DeleteAll();
            CopyAll(rhs);
        }
        return *this;
    }

    Cell* Prior(unsigned int prio) const;

    bool Insert(const Cell* newCell);

    bool Insert(unsigned int Prio, const std::string& name);

    bool Insert(unsigned int prio, const std::string& name, const std::string& anam);

    void DeleteMax(std::string& nameOut);

    void Display() const;

    friend int Tools::Manager::UI::Menu();

private:
    void CopyAll(const PrioQueue& rhs);

    void DeleteAll();

    static Cell* CloneNode(const Cell* src);
};
}
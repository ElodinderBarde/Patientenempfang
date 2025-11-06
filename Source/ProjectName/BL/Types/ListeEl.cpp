#include "BL/Types/ListeEl.h"

#include <iostream>
#include "Manager/ArrayManager.h"

namespace Messerli::Types {
ListEl::ListEl(Cell* before, Cell* next, const std::string& name, unsigned int prio) :
    Cell(next = nullptr, before = nullptr),
    m_Name(name),
    m_Prio(prio)
{
    // Tools::Manager::AddPatientToList(this);
}

ListEl::ListEl(const std::string& name, unsigned int prio) :
    Cell(nullptr, nullptr),
    m_Name(name),
    m_Prio(prio)

{
    // Tools::Manager::AddPatientToList(this);
}

ListEl::~ListEl() = default;

unsigned int ListEl::GetPrio() const
{
    return m_Prio;
}

void ListEl::SetPrio(unsigned int p)
{
    m_Prio = p;
}

const std::string& ListEl::GetName() const
{
    return m_Name;
}

void ListEl::SetName(std::string& n)
{
    m_Name = n;
}

const std::string& ListEl::GetAnam() const
{
    static const std::string empty;
    return empty;
}

void ListEl::Display()
{
    std::cout << "Patient name: " << GetName() << "\n";
    std::cout << "Priority: " << GetPrio() << "\n";
}
}
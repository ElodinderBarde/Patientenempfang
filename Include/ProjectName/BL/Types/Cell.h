#pragma once
#include <string>

namespace Messerli::Types {
class Cell {
protected:
    Cell* m_next = nullptr;
    Cell* m_before = nullptr;

    Cell(Cell* next, Cell* before) :
        m_next(next),
        m_before(before)
    {
    }

public:
    virtual ~Cell() = default;

    [[nodiscard]] virtual unsigned int GetPrio() const = 0;

    [[nodiscard]] virtual const std::string& GetName() const = 0;

    [[nodiscard]] virtual const std::string& GetAnam() const = 0;

    virtual void Display() = 0;

    void SetBefore(Cell* before)
    {
        m_before = before;
    }

    void SetNext(Cell* next)
    {
        m_next = next;
    }

    [[nodiscard]] Cell* GetBefore() const
    {
        return m_before;
    }

    [[nodiscard]] Cell* GetNext() const
    {
        return m_next;
    }
};
}
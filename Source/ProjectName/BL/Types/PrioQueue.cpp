#include "BL/Types/PrioQueue.h"

#include "ExtListEl.h"

namespace Messerli::Types {
Cell* PrioQueue::Prior(unsigned int prio) const
{
    Cell* it = m_FirstElement;
    Cell* prior = nullptr;

    while (it != nullptr) {
        if (it -> GetPrio() == prio) {
            return it;
        }

        if (it -> GetPrio() > prio) {
            prior = it;
        } else {
            break;
        }
        it = it -> GetNext();
    }
    return prior;
}

bool PrioQueue::Insert(const Cell* newCell)
{
    Cell* node = CloneNode(newCell);
    if (!node) {
        return false;
    }

    if (!m_FirstElement || node -> GetPrio() > m_FirstElement -> GetPrio()) {
        node -> SetNext(m_FirstElement);
        if (m_FirstElement) {
            m_FirstElement -> SetBefore(node);
        }
        m_FirstElement = node;
        return true;
    }

    Cell* cur = m_FirstElement;
    while (cur -> GetNext() && node -> GetPrio() <= cur -> GetNext() -> GetPrio()) {
        cur = cur -> GetNext();
    }

    node -> SetNext(cur -> GetNext());
    node -> SetBefore(cur);
    if (cur -> GetNext())
        cur -> GetNext() -> SetBefore(node);
    cur -> SetNext(node);
    return true;
}

bool PrioQueue::Insert(unsigned int Prio, const std::string& name)
{
    Cell* priorEl = Prior(Prio);
    if (priorEl && priorEl -> GetPrio() == Prio)
        return false;
    Cell* node = new ListEl(name, Prio);
    if (!node) {
        return false;
    }

    if (!m_FirstElement || Prio > m_FirstElement -> GetPrio()) {
        node -> SetNext(m_FirstElement);
        if (m_FirstElement) {
            m_FirstElement -> SetBefore(node);
        }
        m_FirstElement = node;
        return true;
    }

    Cell* cur = m_FirstElement;
    while (cur -> GetNext() && Prio <= cur -> GetNext() -> GetPrio()) {
        cur = cur -> GetNext();
    }

    node -> SetNext(cur -> GetNext());
    node -> SetBefore(cur);
    if (cur -> GetNext())
        cur -> GetNext() -> SetBefore(node);
    cur -> SetNext(node);
    return true;
}

bool PrioQueue::Insert(unsigned int prio, const std::string& name, const std::string& anam)
{
    Cell* priorEl = Prior(prio);
    if (priorEl && priorEl -> GetPrio() == prio)
        return false;

    Cell* node = new ExtListEl(name, prio, anam);
    if (!node) {
        return false;
    }
    if (!m_FirstElement || prio > m_FirstElement -> GetPrio()) {
        node -> SetNext(m_FirstElement);
        if (m_FirstElement) {
            m_FirstElement -> SetBefore(node);
        }
        m_FirstElement = node;
        return true;
    }
    Cell* cur = m_FirstElement;
    while (cur -> GetNext() && prio <= cur -> GetNext() -> GetPrio()) {
        cur = cur -> GetNext();
    }
    node -> SetNext(cur -> GetNext());
    node -> SetBefore(cur);
    if (cur -> GetNext())
        cur -> GetNext() -> SetBefore(node);
    cur -> SetNext(node);
    return true;
}

void PrioQueue::DeleteMax(std::string& nameOut)
{
    if (!m_FirstElement) {
        nameOut . clear();
        return;
    }
    Cell* tmp = m_FirstElement;
    m_FirstElement = m_FirstElement -> GetNext();
    nameOut = tmp -> GetName();
    delete tmp;
}

void PrioQueue::Display() const
{
    unsigned int counter = 0;
    for (Cell* it = m_FirstElement; it != nullptr; it = it -> GetNext()) {
        counter++;
        std::cout << "\n" << counter << ". ";
        it -> Display();
    }
}

void PrioQueue::CopyAll(const PrioQueue& rhs)
{
    if (m_FirstElement != nullptr)
        return;
    Cell* last = nullptr;
    for (Cell* it = rhs . m_FirstElement; it != nullptr; it = it -> GetNext()) {
        if (typeid(*it) == typeid(ExtListEl)) {
            auto* src = static_cast<ExtListEl*>(it);
            auto* node = new ExtListEl(src -> GetName(), src -> GetPrio(), src -> GetAnam());
            if (!m_FirstElement)
                m_FirstElement = node;
            else
                last -> SetNext(node);
            node -> SetBefore(last);
            last = node;
        } else if (typeid(*it) == typeid(ListEl)) {
            auto* src = static_cast<ListEl*>(it);
            auto* node = new ListEl(src -> GetName(), src -> GetPrio());
            if (!m_FirstElement)
                m_FirstElement = node;
            else
                last -> SetNext(node);
            node -> SetBefore(last);
            last = node;
        }
    }
}

void PrioQueue::DeleteAll()
{
    while (m_FirstElement) {
        Cell* tmp = m_FirstElement;
        m_FirstElement = m_FirstElement -> GetNext();
        delete tmp;
    }
    m_FirstElement = nullptr;
}

Cell* PrioQueue::CloneNode(const Cell* src)
{
    if (auto e = dynamic_cast<const ExtListEl*>(src)) {
        return new ExtListEl(e -> GetName(), e -> GetPrio(), e -> GetAnam());
    }
    if (auto l = dynamic_cast<const ListEl*>(src)) {
        return new ListEl(l -> GetName(), l -> GetPrio());
    }
    return nullptr;
}
}
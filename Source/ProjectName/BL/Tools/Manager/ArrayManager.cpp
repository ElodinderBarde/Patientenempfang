#include "BL/Tools/Manager/ArrayManager.h"

#include "ListeEl.h"
#include "Data/DataConfig.h"

#include <iostream>

namespace Messerli::Tools::Manager {
void AddPatientToList(Types::ListEl* el)
{
    using namespace Messerli::Data;
    EnlargePatientArraySize(PatientListLength);
    const auto n = PatientListLength - 1;

    patientList[n] = el;

    if (n > 0) {
        el -> SetBefore(patientList[n - 1]);
        patientList[n - 1] -> SetNext(el);
    } else {
        el -> SetBefore(nullptr);
    }

    const auto nb = GetBeforeAndAfterPatient(el);

    MovePatient(el, nb . before, nb . after);
}

void RemovePatientFromList(Types::ListEl* el)
{
    using namespace Messerli::Data;

    if (!el || !patientList || PatientListLength == 0)
        return;

    int index = -1;

    for (auto i = 0; i < PatientListLength; ++i) {
        if (patientList[i] == el) {
            index = i;
            break;
        }
    }

    if (index == -1)
        return;

    ShortenPatientArraySize(index);
}

void MovePatientUp(Types::ListEl* el)
{
    using namespace Messerli::Data;

    if (!patientList || PatientListLength < 2)
        return;

    int index = -1;
    for (auto i = 0; i < PatientListLength; ++i) {
        if (patientList[i] == el) {
            index = i;
            break;
        }
    }

    if (index <= 0)
        return;

    auto* before = static_cast<Types::ListEl*>(patientList[index - 1]);
    auto* next = (index + 1 < PatientListLength) ? static_cast<Types::ListEl*>(patientList[index + 1]) : nullptr;

    std::swap(patientList[index - 1], patientList[index]);

    el -> SetBefore((index - 2 >= 0) ? static_cast<Types::ListEl*>(patientList[index - 2]) : nullptr);
    el -> SetNext(before);

    before -> SetBefore(el);
    before -> SetNext(next);

    if (next)
        next -> SetBefore(before);
}

void MovePatientBack(Types::ListEl* el)
{
    using namespace Messerli::Data;

    if (!patientList || PatientListLength < 2)
        return;

    int index = -1;
    for (auto i = 0; i < PatientListLength; ++i) {
        if (patientList[i] == el) {
            index = i;
            break;
        }
    }

    if (index < 0 || index >= PatientListLength - 1)
        return;

    auto* next = static_cast<Types::ListEl*>(patientList[index + 1]);
    auto* before = (index > 0) ? static_cast<Types::ListEl*>(patientList[index - 1]) : nullptr;

    std::swap(patientList[index], patientList[index + 1]);

    el -> SetBefore(next);
    el -> SetNext((index + 2 < PatientListLength) ? static_cast<Types::ListEl*>(patientList[index + 2]) : nullptr);

    next -> SetNext(el);
    next -> SetBefore(before);

    if (before)
        before -> SetNext(next);
}

void MovePatient(Types::ListEl* el, const Types::ListEl* beforeEl, const Types::ListEl* nextEl)
{
    auto hasChanged = true;
    auto safetyCounter = 0;

    while (hasChanged && safetyCounter < 10) {
        hasChanged = false;
        ++safetyCounter;

        if (beforeEl && el -> GetPrio() > beforeEl -> GetPrio()) {
            MovePatientUp(el);
            hasChanged = true;
        } else if (nextEl && el -> GetPrio() < nextEl -> GetPrio()) {
            MovePatientBack(el);
            hasChanged = true;
        }

        auto nb = GetBeforeAndAfterPatient(el);
        beforeEl = nb . before;
        nextEl = nb . after;
    }
}

void EnlargePatientArraySize(int n)
{
    using namespace Messerli::Data;

    auto newArray = new Types::Cell*[n + 1];

    for (auto i = 0; i < n; ++i) {
        newArray[i] = patientList ? patientList[i] : nullptr;
    }

    newArray[n] = nullptr;
    delete[] patientList;
    patientList = newArray;
    ++PatientListLength;
}

void ShortenPatientArraySize(int indexToRemove)
{
    using namespace Messerli::Data;

    if (!patientList || PatientListLength <= 0)
        return;

    if (indexToRemove < 0 || indexToRemove >= PatientListLength)
        return;

    auto* before = (indexToRemove > 0) ? static_cast<Types::ListEl*>(patientList[indexToRemove - 1]) : nullptr;

    auto* next = (indexToRemove < PatientListLength - 1) ? static_cast<Types::ListEl*>(patientList[indexToRemove + 1]) : nullptr;

    if (before)
        before -> SetNext(next);
    if (next)
        next -> SetBefore(before);

    auto newLength = PatientListLength - 1;
    auto* newArray = new Types::Cell*[newLength];

    auto newIndex = 0;
    for (auto i = 0; i < PatientListLength; ++i) {
        if (i == indexToRemove)
            continue;

        newArray[newIndex++] = patientList[i];
    }

    if (newLength > 0)
        newArray[newLength - 1] = nullptr;

    delete[] patientList;
    patientList = newArray;
    PatientListLength = newLength;
}

Types::NeighbourPatients GetBeforeAndAfterPatient(const Types::ListEl* el)
{
    using namespace Messerli::Data;
    Types::NeighbourPatients result{nullptr, nullptr, -1};

    for (auto i = 0; i < PatientListLength; ++i) {
        if (patientList[i] == el) {
            result . before = (i > 0) ? dynamic_cast<Types::ListEl*>(patientList[i - 1]) : nullptr;
            result . after = (i < PatientListLength - 1) ? dynamic_cast<Types::ListEl*>(patientList[i + 1]) : nullptr;
            result . index = i;
            break;
        }
    }
    return result;
}

void DisplayPatientsByPriority()
{
    using namespace Messerli::Data;
    using namespace Messerli::Tools::Manager;

    if (PatientListLength == 0 || !patientList) {
        std::cout << "\nKeine Patienten mehr in der Warteschlange.\n";
        return;
    }
    std::cout << "\n==== Nach Behandlung von höchster Priorität ====\n\n\n";

    auto* treated = dynamic_cast<Types::ListEl*>(patientList[0]);
    if (treated) {
        std::cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~\n";

        std::cout << "\nIn Behandlung: \n";
        treated -> Display();
        std::cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    }

    RemovePatientFromList(treated);

    for (auto i = 0; i < PatientListLength; ++i) {
        auto* el = dynamic_cast<Types::ListEl*>(patientList[i]);
        if (el)
            el -> Display();
    }
}
}
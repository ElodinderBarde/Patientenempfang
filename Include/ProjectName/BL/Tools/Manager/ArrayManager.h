#pragma once
#include "BL/Types/ListeEl.h"

namespace Messerli::Tools::Manager
{
void AddPatientToList(Types::ListEl* el);

void RemovePatientFromList(Types::ListEl* el);

void MovePatientUp(Types::ListEl* el);

void MovePatientBack(Types::ListEl* el);

void MovePatient(Types::ListEl* el, const Types::ListEl* beforeEl, const Types::ListEl* nextEl);

void EnlargePatientArraySize(int n);

void ShortenPatientArraySize(int indexToRemove);

Types::NeighbourPatients GetBeforeAndAfterPatient(const Types::ListEl* el);

void DisplayPatientsByPriority();

}

#ifndef MATCHINGVALIDATOR_H
#define MATCHINGVALIDATOR_H

#include <string>
#include <vector>

#include "DataModel.h"

// Niezależnie od metody sprawdza, czy wynik opisuje poprawne dopasowanie zbiorów a i b:
// każdy punkt dokładnie raz, pary w progu, zgodne odległości i koszty.
// Zwraca listę wykrytych problemów; pusta lista oznacza poprawny wynik.
std::vector<std::string> findMatchingErrors(const MatchingResult& result, const Dataset& a, const Dataset& b);

#endif

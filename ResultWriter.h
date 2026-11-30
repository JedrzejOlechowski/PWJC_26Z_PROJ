#ifndef RESULTWRITER_H
#define RESULTWRITER_H

#include <filesystem>
#include <string>

#include "DataModel.h"

// Tekst wyniku w formacie ze specyfikacji (rozdział 4).
std::string formatResult(const MatchingResult& result);

// Zapisuje wynik do pliku tymczasowego i dopiero po udanym zapisie nadaje mu docelową nazwę,
// aby po błędzie nie pozostał niekompletny plik udający poprawny wynik.
void writeResult(const MatchingResult& result, const std::filesystem::path& outputPath);

#endif

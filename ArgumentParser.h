#ifndef ARGUMENTPARSER_H
#define ARGUMENTPARSER_H

#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

enum class SolverMode { Basic, Exact, Local };

// Ustawienia uruchomienia odczytane z linii poleceń.
struct Config {
    std::filesystem::path fileA;
    std::filesystem::path fileB;
    double threshold = 0.0;
    double penalty = 0.0;
    std::filesystem::path output;
    // Po zakończeniu etapu 3 domyślnym trybem ma być local (wymóg specyfikacji).
    SolverMode mode = SolverMode::Basic;
    int threads = 1;
    bool showHelp = false;
};

// Błąd w argumentach programu; main() kończy się wtedy osobnym kodem i podpowiedzią --help.
class ArgumentError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Odczytuje argumenty bez nazwy programu (czyli argv[1..argc-1]).
// Gdy wśród argumentów jest --help, pozostałe nie są sprawdzane.
Config parseArguments(const std::vector<std::string>& args);

std::string usageText(const std::string& programName);

std::string modeName(SolverMode mode);

#endif

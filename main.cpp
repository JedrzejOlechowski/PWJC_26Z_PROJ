#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "ArgumentParser.h"
#include "BasicSolver.h"
#include "DataLoader.h"
#include "MatchingValidator.h"
#include "ResultWriter.h"

namespace {

constexpr int kExitDataError = 1;
constexpr int kExitArgumentError = 2;

// Wybór metody na podstawie --mode; obsługa plików nie zależy od wybranej metody.
MatchingResult solve(const Config& config, const Dataset& a, const Dataset& b) {
    switch (config.mode) {
        case SolverMode::Basic:
            return solveBasic(a, b, config.threshold, config.penalty);
        case SolverMode::Exact:
        case SolverMode::Local:
            break;
    }
    throw std::runtime_error("mode '" + modeName(config.mode) + "' is not implemented yet");
}

} // namespace

int main(int argc, char* argv[]) {
    const std::string programName = argc > 0 ? argv[0] : "prog";

    try {
        const Config config = parseArguments(std::vector<std::string>(argv + 1, argv + argc));
        if (config.showHelp) {
            std::cout << usageText(programName);
            return 0;
        }

        const Dataset a = readDataset(config.fileA);
        const Dataset b = readDataset(config.fileB);
        if (a.dimension != b.dimension) {
            throw std::runtime_error("dimension mismatch: " + config.fileA.string() + " has dimension "
                                     + std::to_string(a.dimension) + ", " + config.fileB.string()
                                     + " has dimension " + std::to_string(b.dimension));
        }

        const MatchingResult result = solve(config, a, b);

        // Ostatnia kontrola przed zapisem: niepoprawny wynik nie może trafić do pliku.
        const std::vector<std::string> errors = findMatchingErrors(result, a, b);
        if (!errors.empty()) {
            throw std::logic_error("internal error, solver returned an invalid matching: " + errors.front());
        }

        writeResult(result, config.output);
        std::cout << result.mode << ": " << result.matches.size() << " matches, total_cost "
                  << result.totalCost << " -> " << config.output.string() << '\n';
        return 0;
    } catch (const ArgumentError& error) {
        std::cerr << "Error: " << error.what() << '\n'
                  << "Run '" << programName << " --help' for usage.\n";
        return kExitArgumentError;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return kExitDataError;
    }
}

#include "ResultWriter.h"

#include <fstream>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <system_error>

namespace {

// Specyfikacja wymaga co najmniej 12 cyfr znaczących; 15 nie pokazuje jeszcze szumu typu 2.1000000000000001.
constexpr int kSignificantDigits = 15;

} // namespace

std::string formatResult(const MatchingResult& result) {
    std::ostringstream out;
    // Kropka jako separator dziesiętny niezależnie od ustawień systemu.
    out.imbue(std::locale::classic());
    out.precision(kSignificantDigits);

    out << "mode " << result.mode << '\n'
        << "status " << result.status << '\n'
        << "dimension " << result.dimension << '\n'
        << "threshold " << result.threshold << '\n'
        << "unmatched_penalty " << result.penalty << '\n';

    out << "matches " << result.matches.size() << '\n';
    for (const Match& match : result.matches) {
        out << match.idA << ' ' << match.idB << ' ' << match.distance << '\n';
    }

    out << "unmatched_a " << result.unmatchedA.size() << '\n';
    for (const std::string& id : result.unmatchedA) {
        out << id << '\n';
    }
    out << "unmatched_b " << result.unmatchedB.size() << '\n';
    for (const std::string& id : result.unmatchedB) {
        out << id << '\n';
    }

    out << "distance_cost " << result.distanceCost << '\n'
        << "penalty_cost " << result.penaltyCost << '\n'
        << "total_cost " << result.totalCost << '\n';
    return out.str();
}

void writeResult(const MatchingResult& result, const std::filesystem::path& outputPath) {
    std::filesystem::path tempPath = outputPath;
    tempPath += ".tmp";

    {
        std::ofstream out(tempPath, std::ios::binary | std::ios::trunc);
        if (!out) {
            throw std::runtime_error(outputPath.string() + ": cannot open output file for writing");
        }
        out << formatResult(result);
        out.close();
        if (!out) {
            std::error_code ignored;
            std::filesystem::remove(tempPath, ignored);
            throw std::runtime_error(outputPath.string() + ": error while writing output file");
        }
    }

    std::error_code ec;
    std::filesystem::rename(tempPath, outputPath, ec);
    if (ec) {
        std::error_code ignored;
        std::filesystem::remove(tempPath, ignored);
        throw std::runtime_error(outputPath.string() + ": cannot create output file (" + ec.message() + ")");
    }
}

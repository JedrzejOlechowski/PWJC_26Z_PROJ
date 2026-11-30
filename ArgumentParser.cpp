#include "ArgumentParser.h"
#include "NumberParsing.h"

#include <algorithm>
#include <cmath>
#include <system_error>

namespace {

constexpr std::size_t kPositionalCount = 5;

double parseFiniteNumber(const std::string& text, const std::string& name) {
    double value = 0.0;
    if (!parseDouble(text, value) || !std::isfinite(value)) {
        throw ArgumentError(name + " must be a finite number, got '" + text + "'");
    }
    return value;
}

SolverMode parseMode(const std::string& text) {
    if (text == "basic") return SolverMode::Basic;
    if (text == "exact") return SolverMode::Exact;
    if (text == "local") return SolverMode::Local;
    throw ArgumentError("--mode must be basic, exact or local, got '" + text + "'");
}

// Czy dwie ścieżki wskazują ten sam plik (także przez inną zapisaną ścieżkę lub dowiązanie).
bool samePath(const std::filesystem::path& a, const std::filesystem::path& b) {
    std::error_code ec;
    if (std::filesystem::exists(a, ec) && std::filesystem::exists(b, ec)) {
        const bool same = std::filesystem::equivalent(a, b, ec);
        if (!ec) {
            return same;
        }
    }
    // Ścieżki bezwzględne, aby "b.txt" i "./b.txt" były rozpoznane jako ten sam plik, nawet gdy jeszcze nie istnieje.
    const auto normalized = [&ec](const std::filesystem::path& path) {
        return std::filesystem::weakly_canonical(std::filesystem::absolute(path, ec), ec);
    };
    return normalized(a) == normalized(b);
}

} // namespace

Config parseArguments(const std::vector<std::string>& args) {
    Config config;
    if (std::find(args.begin(), args.end(), "--help") != args.end()) {
        config.showHelp = true;
        return config;
    }

    if (args.size() < kPositionalCount) {
        throw ArgumentError("expected 5 arguments: <fileA> <fileB> <threshold> <penalty> <output>, got "
                            + std::to_string(args.size()));
    }
    for (std::size_t i = 0; i < kPositionalCount; ++i) {
        if (args[i].starts_with("--")) {
            throw ArgumentError("options must follow the 5 positional arguments, got '" + args[i] + "'");
        }
    }

    config.fileA = args[0];
    config.fileB = args[1];
    config.threshold = parseFiniteNumber(args[2], "threshold");
    config.penalty = parseFiniteNumber(args[3], "penalty");
    config.output = args[4];

    if (config.threshold < 0.0) {
        throw ArgumentError("threshold must be >= 0, got '" + args[2] + "'");
    }
    if (config.penalty <= 0.0) {
        throw ArgumentError("penalty must be > 0, got '" + args[3] + "'");
    }
    if (samePath(config.output, config.fileA) || samePath(config.output, config.fileB)) {
        throw ArgumentError("output must not point to an input file: '" + args[4] + "'");
    }

    bool modeSeen = false;
    bool threadsSeen = false;
    for (std::size_t i = kPositionalCount; i < args.size(); i += 2) {
        const std::string& option = args[i];
        if (option != "--mode" && option != "--threads") {
            throw ArgumentError("unknown option '" + option + "'");
        }
        if (i + 1 >= args.size()) {
            throw ArgumentError("missing value for " + option);
        }
        const std::string& value = args[i + 1];

        if (option == "--mode") {
            if (modeSeen) throw ArgumentError("--mode given more than once");
            modeSeen = true;
            config.mode = parseMode(value);
        } else {
            if (threadsSeen) throw ArgumentError("--threads given more than once");
            threadsSeen = true;
            if (!parseInt(value, config.threads) || config.threads < 1) {
                throw ArgumentError("--threads must be a positive integer, got '" + value + "'");
            }
        }
    }

    return config;
}

std::string usageText(const std::string& programName) {
    return "Usage:\n"
           "  " + programName + " <fileA> <fileB> <threshold> <penalty> <output> [--mode basic|exact|local] [--threads N]\n"
           "  " + programName + " --help\n"
           "\n"
           "Arguments:\n"
           "  fileA, fileB   input point sets (header 'dimension n', 'points m', then m records)\n"
           "  threshold      maximal distance R of a pair, finite, R >= 0\n"
           "  penalty        cost lambda of one unmatched point, finite, lambda > 0\n"
           "  output         result file, must differ from both input files\n"
           "\n"
           "Options:\n"
           "  --mode M       basic (greedy, default), exact (global optimum), local (local search)\n"
           "  --threads N    number of computation threads, N >= 1 (default 1)\n"
           "  --help         show this text\n"
           "\n"
           "Exit codes: 0 success, 1 data or file error, 2 invalid arguments.\n";
}

std::string modeName(SolverMode mode) {
    switch (mode) {
        case SolverMode::Basic: return "basic";
        case SolverMode::Exact: return "exact";
        case SolverMode::Local: return "local";
    }
    return "unknown";
}

#include "../ResultWriter.h"

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <sstream>

namespace {
// Wynik z przykładu basic w specyfikacji (rozdział 4).
MatchingResult basicExample() {
    MatchingResult result;
    result.mode = "exact";
    result.status = "global_optimum";
    result.dimension = 2;
    result.threshold = 1.5;
    result.penalty = 1.0;
    result.matches = {{"A1", "B1", 1.0}, {"A2", "B2", 1.0}};
    result.unmatchedA = {"A3"};
    result.unmatchedB = {"B3"};
    result.distanceCost = 2.0;
    result.penaltyCost = 2.0;
    result.totalCost = 4.0;
    return result;
}

std::string readFile(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream content;
    content << in.rdbuf();
    return content.str();
}
} // namespace

TEST_CASE("formatResult matches the example from the specification") {
    const std::string expected =
        "mode exact\n"
        "status global_optimum\n"
        "dimension 2\n"
        "threshold 1.5\n"
        "unmatched_penalty 1\n"
        "matches 2\n"
        "A1 B1 1\n"
        "A2 B2 1\n"
        "unmatched_a 1\n"
        "A3\n"
        "unmatched_b 1\n"
        "B3\n"
        "distance_cost 2\n"
        "penalty_cost 2\n"
        "total_cost 4\n";

    REQUIRE(formatResult(basicExample()) == expected);
}

TEST_CASE("formatResult writes empty sections without records") {
    MatchingResult result;
    result.mode = "basic";
    result.status = "feasible";
    result.dimension = 2;
    result.penalty = 1.0;

    const std::string text = formatResult(result);

    REQUIRE(text.find("matches 0\nunmatched_a 0\nunmatched_b 0\ndistance_cost 0\n") != std::string::npos);
}

TEST_CASE("formatResult keeps at least 12 significant digits without float noise") {
    MatchingResult result = basicExample();
    result.matches = {{"A1", "B1", 1.0 / 3.0}};
    result.distanceCost = 1.0 + 1.1;

    const std::string text = formatResult(result);

    REQUIRE(text.find("A1 B1 0.333333333333333\n") != std::string::npos);
    REQUIRE(text.find("distance_cost 2.1\n") != std::string::npos);
}

TEST_CASE("writeResult creates the file and leaves no temporary file") {
    const auto path = std::filesystem::temp_directory_path() / "pwjc_writer_ok.txt";
    std::filesystem::remove(path);

    writeResult(basicExample(), path);

    REQUIRE(readFile(path) == formatResult(basicExample()));
    REQUIRE_FALSE(std::filesystem::exists(path.string() + ".tmp"));
    std::filesystem::remove(path);
}

TEST_CASE("writeResult fails for a missing directory and creates nothing") {
    const auto directory = std::filesystem::temp_directory_path() / "pwjc_missing_directory";
    std::filesystem::remove_all(directory);
    const auto path = directory / "result.txt";

    REQUIRE_THROWS(writeResult(basicExample(), path));
    REQUIRE_FALSE(std::filesystem::exists(directory));
}

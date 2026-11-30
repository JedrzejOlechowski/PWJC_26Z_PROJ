#include "../BasicSolver.h"
#include "../DataLoader.h"
#include "../MatchingValidator.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {
const std::filesystem::path kExamples = std::filesystem::path(PROJECT_SOURCE_DIR) / "PWJC_przyklady";

struct ExampleCase {
    std::string id;
    std::string fileA;
    std::string fileB;
    double threshold;
    double penalty;
    double optimalCost;
};

// Wczytuje scenariusze z cases.csv dostarczonego przez prowadzącego.
std::vector<ExampleCase> readCases() {
    std::ifstream in(kExamples / "cases.csv");
    REQUIRE(in);
    std::vector<ExampleCase> cases;
    std::string line;
    std::getline(in, line);  // nagłówek
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        std::vector<std::string> fields;
        std::stringstream stream(line);
        std::string field;
        while (std::getline(stream, field, ',')) fields.push_back(field);
        REQUIRE(fields.size() >= 6);
        cases.push_back({fields[0], fields[1], fields[2], std::stod(fields[3]), std::stod(fields[4]),
                         std::stod(fields[5])});
    }
    return cases;
}

Dataset makeDataset(std::vector<Point> points) {
    Dataset dataset;
    dataset.dimension = 2;
    dataset.points = std::move(points);
    return dataset;
}
} // namespace

TEST_CASE("solveBasic returns a valid matching for every example case") {
    const std::vector<ExampleCase> cases = readCases();
    REQUIRE(cases.size() == 11);

    for (const ExampleCase& example : cases) {
        INFO("case " << example.id);
        const Dataset a = readDataset(kExamples / example.fileA);
        const Dataset b = readDataset(kExamples / example.fileB);

        const MatchingResult result = solveBasic(a, b, example.threshold, example.penalty);

        REQUIRE(findMatchingErrors(result, a, b).empty());
        REQUIRE(result.mode == "basic");
        REQUIRE(result.status == "feasible");
        // Metoda zachłanna nie może dać kosztu niższego niż optimum z wzorca.
        REQUIRE(result.totalCost >= example.optimalCost - 1e-6 * std::max(1.0, example.optimalCost));
    }
}

TEST_CASE("solveBasic pairs two points when d <= R and d < 2 * penalty") {
    const Dataset a = makeDataset({{"A1", {0.0, 0.0}}});
    const Dataset b = makeDataset({{"B1", {3.0, 4.0}}});

    const MatchingResult result = solveBasic(a, b, 5.0, 3.0);

    REQUIRE(result.matches.size() == 1);
    REQUIRE_THAT(result.totalCost, Catch::Matchers::WithinAbs(5.0, 1e-9));
}

TEST_CASE("solveBasic never pairs points farther than the threshold") {
    const Dataset a = makeDataset({{"A1", {0.0, 0.0}}});
    const Dataset b = makeDataset({{"B1", {3.0, 4.0}}});

    const MatchingResult result = solveBasic(a, b, 4.0, 10.0);

    REQUIRE(result.matches.empty());
    REQUIRE_THAT(result.totalCost, Catch::Matchers::WithinAbs(20.0, 1e-9));
}

TEST_CASE("findMatchingErrors detects broken results") {
    const Dataset a = makeDataset({{"A1", {0.0, 0.0}}, {"A2", {10.0, 0.0}}});
    const Dataset b = makeDataset({{"B1", {0.0, 1.0}}});
    MatchingResult valid = solveBasic(a, b, 2.0, 5.0);
    REQUIRE(findMatchingErrors(valid, a, b).empty());

    SECTION("point used twice") {
        MatchingResult broken = valid;
        broken.unmatchedB.push_back("B1");
        REQUIRE_FALSE(findMatchingErrors(broken, a, b).empty());
    }
    SECTION("point missing") {
        MatchingResult broken = valid;
        broken.unmatchedA.clear();
        REQUIRE_FALSE(findMatchingErrors(broken, a, b).empty());
    }
    SECTION("pair over threshold") {
        MatchingResult broken = valid;
        broken.threshold = 0.5;
        REQUIRE_FALSE(findMatchingErrors(broken, a, b).empty());
    }
    SECTION("wrong total cost") {
        MatchingResult broken = valid;
        broken.totalCost += 1.0;
        REQUIRE_FALSE(findMatchingErrors(broken, a, b).empty());
    }
}

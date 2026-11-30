#include "../ArgumentParser.h"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

namespace {
std::vector<std::string> withOptions(std::vector<std::string> options) {
    std::vector<std::string> args = {"a.txt", "b.txt", "1.5", "1", "out.txt"};
    args.insert(args.end(), options.begin(), options.end());
    return args;
}
} // namespace

TEST_CASE("parseArguments reads the five positional arguments and defaults") {
    const Config config = parseArguments(withOptions({}));

    REQUIRE(config.fileA == "a.txt");
    REQUIRE(config.fileB == "b.txt");
    REQUIRE(config.threshold == 1.5);
    REQUIRE(config.penalty == 1.0);
    REQUIRE(config.output == "out.txt");
    REQUIRE(config.mode == SolverMode::Basic);
    REQUIRE(config.threads == 1);
    REQUIRE_FALSE(config.showHelp);
}

TEST_CASE("parseArguments reads --mode and --threads in any order") {
    const Config config = parseArguments(withOptions({"--threads", "4", "--mode", "exact"}));

    REQUIRE(config.mode == SolverMode::Exact);
    REQUIRE(config.threads == 4);
}

TEST_CASE("parseArguments accepts threshold 0 and exponent notation") {
    const Config config = parseArguments({"a.txt", "b.txt", "0", "2.5e-1", "out.txt"});

    REQUIRE(config.threshold == 0.0);
    REQUIRE(config.penalty == 0.25);
}

TEST_CASE("--help does not require other arguments") {
    REQUIRE(parseArguments({"--help"}).showHelp);
    REQUIRE(parseArguments({"a.txt", "--help"}).showHelp);
}

TEST_CASE("parseArguments rejects invalid arguments") {
    REQUIRE_THROWS_AS(parseArguments({}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "1", "1"}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "abc", "1", "out.txt"}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "1,5", "1", "out.txt"}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "-1", "1", "out.txt"}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "nan", "1", "out.txt"}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "1", "0", "out.txt"}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "1", "-2", "out.txt"}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "1", "inf", "out.txt"}), ArgumentError);
}

TEST_CASE("parseArguments rejects invalid options") {
    REQUIRE_THROWS_AS(parseArguments(withOptions({"--mode", "fast"})), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments(withOptions({"--mode"})), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments(withOptions({"--threads", "0"})), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments(withOptions({"--threads", "2.5"})), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments(withOptions({"--verbose"})), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments(withOptions({"--mode", "basic", "--mode", "exact"})), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"--mode", "basic", "a.txt", "b.txt", "1", "1", "out.txt"}), ArgumentError);
}

TEST_CASE("parseArguments rejects output pointing to an input file") {
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "1", "1", "a.txt"}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"dir/a.txt", "b.txt", "1", "1", "dir/../dir/a.txt"}), ArgumentError);
    REQUIRE_THROWS_AS(parseArguments({"a.txt", "b.txt", "1", "1", "./b.txt"}), ArgumentError);
}

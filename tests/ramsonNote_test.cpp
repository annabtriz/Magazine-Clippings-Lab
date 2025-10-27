#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/ramsonNote.hpp"


#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>

using namespace std;

string readFile(const filesystem::path& filePath) {
    cout << "Trying to open file: " << filesystem::absolute(filePath) << endl;

    if (!filesystem::exists(filePath)) {
        cerr << "Error: File does not exist: " << filesystem::absolute(filePath) << endl;
        return "";
    }
    else {
        cerr << "Yay! File opened successfully!\n";
    }

    ifstream file(filePath, ios::in);
    if (!file.is_open()) {
        cerr << "Error: Could not open file: " << filesystem::absolute(filePath) << endl;
        return "";
    }

    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

TEST_CASE("Basic true cases") {
    REQUIRE(canCreateNote("a", {"a"}) == true);
    REQUIRE(canCreateNote("a", {"ab"}) == true);
    REQUIRE(canCreateNote("abc", {"a", "b", "c"}) == true);
    REQUIRE(canCreateNote("The bird is red!", {
        "I write a lot.",
        "To and fro.",
        "Here be deadly dragons!"
    }) == true);
}

TEST_CASE("Basic false cases") {
    REQUIRE(canCreateNote("a", {"b"}) == false);
    REQUIRE(canCreateNote("a", {"b", "c"}) == false);
    REQUIRE(canCreateNote("The bird is red", {
        "I write a lot.",
        "To and fro."
    }) == false);
}

TEST_CASE("Plays") {
    filesystem::path playsDir = filesystem::current_path().parent_path() / "plays";
    string othello = readFile(playsDir / "othello.txt");
    string romeo   = readFile(playsDir / "romeo_and_juliet.txt");

    REQUIRE(!othello.empty());
    REQUIRE(!romeo.empty());

    bool result = canCreateNote(romeo, {othello});
    cout << "\nCan Othello recreate Romeo and Juliet? "
         << (result ? "Yes" : "No") << endl;

    BENCHMARK("Check if Othello can create Romeo and Juliet") {
        return canCreateNote(romeo, {othello});
    };
}
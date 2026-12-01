#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "process_numbers.hpp"

namespace {

struct Split {
    std::string odds;
    std::string evens;
};

Split run(const std::string& input) {
    std::istringstream numbers{input};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    return {odds.str(), evens.str()};
}

// A trailing space before the newline in odds.txt is accepted,
// so compare odds with it stripped.
std::string strip_trailing_space(std::string s) {
    if (s.size() >= 2 && s[s.size() - 2] == ' ') {
        s.erase(s.size() - 2, 1);
    }
    return s;
}

}  // namespace

TEST(ProcessNumbersTests, EvensAreWrittenOneToALine) {
    std::istringstream numbers{"4 2 6"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(evens.str(), "2\n4\n6\n");
}

TEST(ProcessNumbersTests, SampleInputFromSpec) {
    auto r = run("3 7 2 8 9 1 4 6 5");
    EXPECT_EQ(strip_trailing_space(r.odds), "1 3 5 7 9\n");
    EXPECT_EQ(r.evens, "2\n4\n6\n8\n");
}

TEST(ProcessNumbersTests, OddsAreSortedAscending) {
    EXPECT_EQ(strip_trailing_space(run("9 1 5 3 7").odds), "1 3 5 7 9\n");
}

TEST(ProcessNumbersTests, EvensAreSortedAscending) {
    EXPECT_EQ(run("8 2 6 4").evens, "2\n4\n6\n8\n");
}

TEST(ProcessNumbersTests, OddsEndWithNewline) {
    auto r = run("5");
    ASSERT_FALSE(r.odds.empty());
    EXPECT_EQ(r.odds.back(), '\n');
}

TEST(ProcessNumbersTests, OddsAreOnOneLine) {
    auto r = run("1 3 5");
    EXPECT_EQ(r.odds.find('\n'), r.odds.size() - 1);
}

TEST(ProcessNumbersTests, EmptyInput) {
    auto r = run("");
    EXPECT_EQ(r.odds, "\n");
    EXPECT_EQ(r.evens, "");
}

TEST(ProcessNumbersTests, OnlyOdds) {
    auto r = run("7 3 1");
    EXPECT_EQ(strip_trailing_space(r.odds), "1 3 7\n");
    EXPECT_EQ(r.evens, "");
}

TEST(ProcessNumbersTests, OnlyEvens) {
    auto r = run("6 2 4");
    EXPECT_EQ(r.odds, "\n");
    EXPECT_EQ(r.evens, "2\n4\n6\n");
}

TEST(ProcessNumbersTests, DuplicatesAreKept) {
    auto r = run("3 2 3 2 1");
    EXPECT_EQ(strip_trailing_space(r.odds), "1 3 3\n");
    EXPECT_EQ(r.evens, "2\n2\n");
}

TEST(ProcessNumbersTests, NegativeOddsAreOdd) {
    auto r = run("-3 -1 -5");
    EXPECT_EQ(strip_trailing_space(r.odds), "-5 -3 -1\n");
    EXPECT_EQ(r.evens, "");
}

TEST(ProcessNumbersTests, NegativeEvensAndZero) {
    auto r = run("0 -2 -4");
    EXPECT_EQ(r.odds, "\n");
    EXPECT_EQ(r.evens, "-4\n-2\n0\n");
}

TEST(ProcessNumbersTests, MixedSignsSortedNumerically) {
    auto r = run("10 -7 3 -2 0 -11 8");
    EXPECT_EQ(strip_trailing_space(r.odds), "-11 -7 3\n");
    EXPECT_EQ(r.evens, "-2\n0\n8\n10\n");
}

TEST(ProcessNumbersTests, MultiDigitNumbersSortNumericallyNotAsText) {
    auto r = run("100 20 3 15");
    EXPECT_EQ(strip_trailing_space(r.odds), "3 15\n");
    EXPECT_EQ(r.evens, "20\n100\n");
}

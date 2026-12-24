#include "parser.hpp"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

namespace {
class ParserErrorTest : public testing::TestWithParam<std::string> {};
}  // namespace

TEST_P(ParserErrorTest, CheckTheInvalidString) {
  const auto& line = GetParam();
  const auto evaluate = [&line] { return Parser(line).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

INSTANTIATE_TEST_SUITE_P(DivisionByZero, ParserErrorTest,
                         testing::Values("5 / 0", "12 / (3 - 3)"));

INSTANTIATE_TEST_SUITE_P(EmptyInput, ParserErrorTest,
                         testing::Values("", " \t\n "));

INSTANTIATE_TEST_SUITE_P(InvalidOperands, ParserErrorTest,
                         testing::Values("3 + abc", "4 +"));

INSTANTIATE_TEST_SUITE_P(InvalidOperators, ParserErrorTest,
                         testing::Values("4 2", "2 + * 3"));

INSTANTIATE_TEST_SUITE_P(UnmatchedParentheses, ParserErrorTest,
                         testing::Values("(1 + 2", "1 + 2)"));

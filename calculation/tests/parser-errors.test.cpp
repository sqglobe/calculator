#include "parser.hpp"

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

TEST(ParserTest, DivisionByZero) {
  const std::string in = "5 / 0";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

TEST(ParserTest, DivisionByComputedZero) {
  const std::string in = "12 / (3 - 3)";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

TEST(ParserTest, EmptyInput) {
  const std::string in = "";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

TEST(ParserTest, WhitespaceOnlyInput) {
  const std::string in = " \t\n ";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

TEST(ParserTest, NonNumericOperand) {
  const std::string in = "3 + abc";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

TEST(ParserTest, MissingOperand) {
  const std::string in = "4 +";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

TEST(ParserTest, MissingOperator) {
  const std::string in = "4 2";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

TEST(ParserTest, InvalidOperatorSequence) {
  const std::string in = "2 + * 3";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

TEST(ParserTest, MissingClosingParenthesis) {
  const std::string in = "(1 + 2";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

TEST(ParserTest, UnexpectedClosingParenthesis) {
  const std::string in = "1 + 2)";
  const auto evaluate = [&in] { return Parser(in).evaluate(); };
  EXPECT_THROW(evaluate(), std::runtime_error);
}

#include "parser.hpp"

#include <gtest/gtest.h>
#include <string>

TEST(ParserTest, SimpleSum) {
  const std::string in = "1 + 2";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 3);
}

TEST(ParserTest, SimpleMul) {
  const std::string in = "4.2 * 2";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 8.4);
}

TEST(ParserTest, SimpleSub) {
  const std::string in = "4.2 - 0.1";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 4.1);
}

TEST(ParserTest, SimpleDiv) {
  const std::string in = "4.2 / 0.1";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 42);
}

TEST(ParserTest, SingleNumber) {
  const std::string in = "123.75";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 123.75);
}

TEST(ParserTest, MultiplicationBeforeAddition) {
  const std::string in = "2+3*4";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 14);
}

TEST(ParserTest, DivisionBeforeSubtraction) {
  const std::string in = "10 - 8 / 2";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 6);
}

TEST(ParserTest, ParenthesesOverridePrecedence) {
  const std::string in = "(2 + 3) * 4";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 20);
}

TEST(ParserTest, NestedParentheses) {
  const std::string in = "36 / (2 * (5 - 2))";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 6);
}

TEST(ParserTest, SubtractionIsLeftAssociative) {
  const std::string in = "20 - 5 - 3";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 12);
}

TEST(ParserTest, DivisionIsLeftAssociative) {
  const std::string in = "24 / 4 / 2";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 3);
}

TEST(ParserTest, DivisionAndMultiplicationLeftToRight) {
  const std::string in = "12 / 3 * 2";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 8);
}

TEST(ParserTest, SignedOperands) {
  const std::string in = "-2.5 * +4";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, -10);
}

TEST(ParserTest, SubtractNegativeNumber) {
  const std::string in = "5 - -3";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 8);
}

TEST(ParserTest, FractionalQuotient) {
  const std::string in = "7 / 2";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 3.5);
}

TEST(ParserTest, ZeroNumerator) {
  const std::string in = "0 / 5";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 0);
}

TEST(ParserTest, MixedWhitespace) {
  const std::string in = " \t( 6 +\n2 ) * 3  \n";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 24);
}

TEST(ParserTest, ScientificNotation) {
  const std::string in = "1.5e2 + 5e-1";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 150.5);
}

TEST(ParserTest, PrecedenceForEqualOperations) {
  const std::string in = "10 - 3 + 2";
  const auto res = Parser(in).evaluate();
  EXPECT_DOUBLE_EQ(res, 9);
}


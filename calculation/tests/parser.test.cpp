#include "parser.hpp"

#include <gtest/gtest.h>

#include <string>

namespace {
struct TestParam {
  std::string line;
  double expected;
};

class ParserTest : public testing::TestWithParam<TestParam> {};
}  // namespace

TEST_P(ParserTest, CheckTheValidString) {
  const auto& [line, expected] = GetParam();
  const auto res = Parser(line).evaluate();
  EXPECT_DOUBLE_EQ(res, expected);
}

INSTANTIATE_TEST_SUITE_P(SimpleOperations, ParserTest,
                         testing::Values(TestParam{"1 + 2", 3},
                                         TestParam{"4.2 * 2", 8.4},
                                         TestParam{"4.2 - 0.1", 4.1},
                                         TestParam{"4.2 / 0.1", 42},
                                         TestParam{"123.75", 123.75},
                                         TestParam{"-2.5 * +4", -10},
                                         TestParam{"5 - -3", 8},
                                         TestParam{"7 / 2", 3.5},
                                         TestParam{"0 / 5", 0},
                                         TestParam{"1.5e2 + 5e-1", 150.5}));

INSTANTIATE_TEST_SUITE_P(MultipleOperations, ParserTest,
                         testing::Values(TestParam{"2+3*4", 14},
                                         TestParam{"10 - 8 / 2", 6},
                                         TestParam{"20 - 5 - 3", 12},
                                         TestParam{"24 / 4 / 2", 3},
                                         TestParam{"12 / 3 * 2", 8},
                                         TestParam{"10 - 3 + 2", 9}));

INSTANTIATE_TEST_SUITE_P(Squares, ParserTest,
                         testing::Values(TestParam{"(2 + 3) * 4", 20},
                                         TestParam{"36 / (2 * (5 - 2))", 6},
                                         TestParam{" \t( 6 +\n2 ) * 3  \n", 24}));

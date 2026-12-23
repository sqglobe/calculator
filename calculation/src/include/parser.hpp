#pragma once

#include <sstream>
#include <string>

class Parser {
 public:
  explicit Parser(const std::string& text);
  [[nodiscard]] double evaluate() &&;

 private:
  bool consume(char expected);
  double factor();
  double term();
  double expression();

 private:
  std::istringstream input_;
};
#include "parser.hpp"
#include <exception>
#include <string>

bool Parser::consume(char expected) {
  input_ >> std::ws;
  if (input_.peek() != expected) return false;

  input_.get();
  return true;
}

double Parser::factor() {
  if (consume('(')) {
    const auto result = expression();
    if (!consume(')')) throw std::runtime_error("Missing ')'");
    return result;
  }

  double value;
  if (!(input_ >> value)) throw std::runtime_error("Expected a number");

  return value;
}

double Parser::term() {
  auto result = factor();

  while (true) {
    if (consume('*')) {
      result *= factor();
    } else if (consume('/')) {
      const double rhs = factor();
      if (rhs == 0.0) throw std::runtime_error("Division by zero");
      result /= rhs;
    } else {
      return result;
    }
  }
}

double Parser::expression() {
  auto result = term();

  while (true) {
    if (consume('+')) {
      result += term();
    } else if (consume('-')) {
      result -= term();
    } else {
      return result;
    }
  }
}

Parser::Parser(const std::string& text) : input_(text) {}

double Parser::evaluate() &&{
  const auto result = expression();

  input_ >> std::ws;
  if (input_.peek() != std::char_traits<char>::eof())
    throw std::runtime_error("Unexpected input");

  return result;
}
#include <cassert>

#include "dsa/bracket_validator.hpp"

int main() {
  const auto nested = dsa::validate_brackets("{[()]}");
  assert(nested.valid);

  const auto mismatch = dsa::validate_brackets("{[)]}");
  assert(!mismatch.valid);
  assert(mismatch.position == 2U);
  assert(mismatch.expected == ']');
  assert(mismatch.actual == ')');

  const auto missing = dsa::validate_brackets("function(");
  assert(!missing.valid);
  assert(missing.position == 8U);
  assert(missing.expected == ')');
  assert(missing.actual == '\0');

  const auto quoted = dsa::validate_brackets("{ value: \"[ignored]\\\" still ignored\" }");
  assert(quoted.valid);

  const auto unterminated_quote = dsa::validate_brackets("{ value: 'missing }");
  assert(!unterminated_quote.valid);
  assert(unterminated_quote.expected == '\'');
  assert(unterminated_quote.actual == '\0');
}

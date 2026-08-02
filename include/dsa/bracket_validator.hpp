#pragma once

#include <cstddef>
#include <string_view>
#include <utility>
#include <vector>

namespace dsa {

struct ValidationResult {
  bool valid;
  std::size_t position;
  char expected;
  char actual;
};

inline char closing_for(char opening) {
  switch (opening) {
    case '(':
      return ')';
    case '[':
      return ']';
    case '{':
      return '}';
    default:
      return '\0';
  }
}

inline bool is_opening(char character) {
  return character == '(' || character == '[' || character == '{';
}

inline bool is_closing(char character) {
  return character == ')' || character == ']' || character == '}';
}

inline ValidationResult validate_brackets(std::string_view input) {
  std::vector<std::pair<char, std::size_t>> stack;
  char quote = '\0';
  bool escaped = false;

  for (std::size_t position = 0; position < input.size(); ++position) {
    const char character = input[position];

    if (quote != '\0') {
      if (escaped) {
        escaped = false;
      } else if (character == '\\') {
        escaped = true;
      } else if (character == quote) {
        quote = '\0';
      }
      continue;
    }

    if (character == '\'' || character == '"') {
      quote = character;
      continue;
    }

    if (is_opening(character)) {
      stack.emplace_back(character, position);
      continue;
    }

    if (is_closing(character)) {
      if (stack.empty()) {
        return {false, position, '\0', character};
      }

      const char expected = closing_for(stack.back().first);
      if (character != expected) {
        return {false, position, expected, character};
      }
      stack.pop_back();
    }
  }

  if (quote != '\0') {
    return {false, input.size(), quote, '\0'};
  }

  if (!stack.empty()) {
    return {false, stack.back().second, closing_for(stack.back().first), '\0'};
  }

  return {true, input.size(), '\0', '\0'};
}

}  // namespace dsa

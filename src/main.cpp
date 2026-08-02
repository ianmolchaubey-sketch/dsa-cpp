#include <iostream>
#include <iterator>
#include <string>

#include "dsa/bracket_validator.hpp"

int main(int argc, char* argv[]) {
  if (argc > 1 && std::string(argv[1]) == "--help") {
    std::cout << "Usage: bracket_check < input.txt\n";
    return 0;
  }

  const std::string input{std::istreambuf_iterator<char>(std::cin), std::istreambuf_iterator<char>()};
  const dsa::ValidationResult result = dsa::validate_brackets(input);

  if (result.valid) {
    std::cout << "Valid bracket structure\n";
    return 0;
  }

  std::cerr << "Invalid bracket structure at position " << result.position;
  if (result.expected != '\0') {
    std::cerr << "; expected '" << result.expected << "'";
  }
  if (result.actual != '\0') {
    std::cerr << ", received '" << result.actual << "'";
  }
  std::cerr << '\n';
  return 1;
}

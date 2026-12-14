#include <fstream>
#include <iostream>
#include <string>

int main() {
  std::ifstream f("11_input.txt");
  std::string instruction;

  long long acc = 2026;
  int if_count = 0;
  while (std::getline(f, instruction)) {
    int if_position = instruction.find("if");
    if (if_position != std::string::npos) {
      // perform the if logic, continuing if the condition isn't met
      int equality_position = if_position + 7;
      long long number = std::stoll(instruction.substr(equality_position + 2));
      ++if_count;
      if (instruction[equality_position] == '<') {
        if (acc >= number) continue;
      } else {
        if (acc <= number) continue;
      }
    }
    if (instruction.find(" - ") != std::string::npos) {
      // perform the subtraction logic
      int first_position = instruction.find('=') + 2;
      int end_position = instruction.find(" -");
      int number_length = end_position - first_position;
      long long number =
          std::stoll(instruction.substr(first_position, number_length));
      acc = number - acc;
    } else {
      // perform the addition logic
      int first_position = instruction.find('+') + 2;
      int end_position = instruction.find(" if");  // either npos or location
      int number_length = end_position - first_position;
      long long number =
          std::stoll(instruction.substr(first_position, number_length));
      acc += number;
    }
  }
  std::cout << "Part 1: " << acc << '\n';

  /*
   * for Part 2, the secret is using the if statements to constrain our possible
   * solution set
   *
   * For each of them, there are 2 options, either the conditional holds or it
   * doesn't hold. In that case we have 2 branches, and we can recurse over each
   * to get a possible solution space
   *
   * Once we have that, maybe we can iterate through the entire min/max pairing
   *
   * Actually nvm there are 90 ifs so that's 2^90 possibilities which is just
   * infeasible to brute force
   *
   */
  return 0;
}

#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_set>
#include <vector>

int swap_digit(int number, int prev, int next) {
  if (number == 0) return prev == 0 ? next : 0;
  int result = 0;
  int multiplier = 1;
  while (number > 0) {
    int digit = number % 10;
    if (digit == prev) {
      digit = next;
    }
    result += multiplier * digit;
    multiplier *= 10;
    number /= 10;
  }
  return result;
}

int to_oct(int number) {
  int result = 0;
  int multiplier = 1;
  while (number > 0) {
    int digit = number % 8;
    result += multiplier * digit;
    multiplier *= 10;
    number /= 8;
  }
  return result;
}

int apply(int number, std::string& operation) {
  if (operation == "[7]") {
    number *= 10;
    number += 7;
  } else if (operation == "[1]") {
    number *= 10;
    number += 1;
  } else if (operation == "[*7]") {
    number *= 7;
  } else if (operation == "[*6]") {
    number *= 6;
  } else if (operation == "[bksp]") {
    number /= 10;
  } else if (operation == "[oct]") {
    number = to_oct(number);
  } else if (operation == "[0->5]") {
    number = swap_digit(number, 0, 5);
  } else if (operation == "[1->9]") {
    number = swap_digit(number, 1, 9);
  } else if (operation == "[/3]") {
    number /= 3;
  }
  return number;
}

int main() {
  std::ifstream f("5_input.txt");
  std::vector<std::string> operations;
  std::string operation;
  while (f >> operation) {
    operations.push_back(std::move(operation));
  }

  std::unordered_set<int> reachable = {0};
  std::unordered_set<int> frontier = {0};

  while (true) {
    if (frontier.size() == 0) break;
    std::unordered_set<int> next;
    // only need to push the frontier, then save each operation on the frontier
    // to reachable
    for (int n : frontier) {
      for (std::string& op : operations) {
        int after = apply(n, op);
        if (reachable.contains(after) || after > 9999) continue;
        next.insert(after);
      }
    }
    reachable.insert(next.begin(), next.end());
    // the next frontier
    frontier = std::move(next);
  }

  // sum each reachable number
  std::cout << "Part 1: "
            << std::accumulate(reachable.begin(), reachable.end(), 0) << '\n';

  return 0;
}

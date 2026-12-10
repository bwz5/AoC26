#include <fstream>
#include <iostream>
#include <vector>

int test_window(std::string& line, std::vector<char> candidate, int N) {
  int window_size = candidate.size();
  for (int i = window_size; i < N; i += window_size) {
    for (int j = 0; j < window_size; ++j) {
      if (i + j == N) {
        // then we have found the minimum
        return window_size;
      }
      if (candidate[j] == '?' && line[i + j] != '?') {
        candidate[j] = line[i + j];
      } else if (candidate[j] != line[i + j] && line[i + j] != '?') {
        return -1;
      }
    }
  }
  return window_size;
}

int solve(std::string& line, std::vector<char>& window) {
  window.clear();
  window.push_back(line[0]);
  int N = line.length();

  while (true) {
    int possibility = test_window(line, window, N);
    if (possibility != -1) {
      return possibility;
    }
    window.push_back(line[window.size()]);
  }
  return -1;  // never reachable based on input
}

int main() {
  std::ifstream f("4_input.txt");
  std::string entire;
  std::string line;
  std::vector<char> window;
  // int total_cost = 0;
  while (std::getline(f, line)) {
    // total_cost += solve(line, window);
    entire += line;
  }
  int total_cost = solve(entire, window);

  std::cout << "Part 2: " << total_cost << '\n';

  return 0;
}

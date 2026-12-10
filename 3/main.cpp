#include <fstream>
#include <iostream>
#include <unordered_set>
#include <vector>
int main() {
  std::ifstream f("3_input.txt");
  std::string temp;
  std::vector<std::vector<char>> grid;

  // build the grid
  while (std::getline(f, temp)) {
    grid.push_back(std::vector<char>());
    int N = temp.length();
    for (int i = 0; i < N; ++i) {
      grid.back().push_back(temp[i]);
    }
  }

  int M = grid.size();
  int N = grid[0].size();

  int total = 0;

  std::unordered_set<int> seen;
  for (int row = M - 1; row >= 0; --row) {
    seen.clear();
    for (int col = N - 1; col >= 0; --col) {
      if (grid[row][col] == '#') {
        if (!seen.empty()) {
          // then we check for solutions here
          for (int right : seen) {
            int dist = right - col;
            if (row + dist >= M) continue;               // OOB
            if (grid[row + dist][col] != '#') continue;  // not a solution
            if (grid[row + dist][right] == '#') {
              ++total;  // we have found a solution
            }
          }
        }
        seen.insert(col);
      }
    }
  }
  std::cout << "Part 1: " << total << '\n';

  // Part 2
  // right to left bottom to top, keep track of pairs
  // now for each pair, calculate right distance and down distance, then see if
  // it's possible
  total = 0;

  std::vector<std::pair<int, int>> corners;
  for (int row = M - 1; row >= 0; --row) {
    for (int col = N - 1; col >= 0; --col) {
      // always assuming we are at the top-most corner
      if (grid[row][col] == '#') {
        // check for solutions
        for (auto [c_row, c_col] : corners) {
          if (c_col <= col)
            continue;  // we only want to check columns either equal to or
                       // greater than our own

          int down_dist = c_row - row;
          int hori_dist = c_col - col;
          // now we have to check for left-hand corner
          if (col - down_dist < 0) continue;   // OOB
          if (row + hori_dist >= M) continue;  // OOB
          if (grid[row + hori_dist][col - down_dist] != '#')
            continue;  // no solution

          // bottom most corner
          if (c_row + hori_dist >= M) continue;
          if (c_col - down_dist < 0) continue;
          if (grid[c_row + hori_dist][c_col - down_dist] == '#') ++total;
        }
        corners.push_back({row, col});
      }
    }
  }

  std::cout << "Part 2: " << total << '\n';
  return 0;
}

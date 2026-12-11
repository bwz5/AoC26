#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_set>
#include <vector>

using Grid = std::vector<std::vector<char>>;
using Point = std::pair<int, int>;

struct PairHash {
  template <typename T1, typename T2>
  std::size_t operator()(const std::pair<T1, T2>& p) const noexcept {
    std::size_t h1 = std::hash<T1>{}(p.first);
    std::size_t h2 = std::hash<T2>{}(p.second);

    return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
  }
};

static const std::vector<int> dirX = {0, 1, 0, -1};
static const std::vector<int> dirY = {1, 0, -1, 0};

int min_distance(Grid& grid, const Point& starting_point) {
  std::queue<Point> q;
  std::unordered_set<Point, PairHash> visited;

  int M = grid.size();
  int N = grid[0].size();

  visited.insert(starting_point);
  q.push(starting_point);

  int layer = 0;
  while (!q.empty()) {
    int layer_size = q.size();
    for (int _ = 0; _ < layer_size; ++_) {
      Point p = q.front();
      q.pop();

      int row = p.first;
      int col = p.second;
      if (grid[row][col] == 'S') {
        return layer;  // we have found a solution
      } else if (grid[row][col] == '#') {
        // there is nowhere to go on this tile
        continue;
      }

      // visit the neighbors now
      for (int i = 0; i < 4; ++i) {
        int n_row = row + dirX[i];
        int n_col = col + dirY[i];

        if (n_row < 0 || n_row >= M || n_col < 0 || n_col >= N) {
          continue;
        }
        if (visited.contains({n_row, n_col})) continue;

        visited.insert({n_row, n_col});
        q.push({n_row, n_col});
      }
    }
    ++layer;
  }

  // this means there was no way to get to a shelter
  return -1;
}

int main() {
  std::ifstream f("10_input.txt");
  std::string line;

  Grid grid;
  std::vector<Point> robot_position;

  std::vector<Grid> grids;
  std::vector<std::vector<Point>> robot_positions;

  long long ans = 1;

  while (std::getline(f, line)) {
    if (line.size() <= 1) {
      grids.push_back(grid);
      robot_positions.push_back(robot_position);
      grid.clear();
      robot_position.clear();
      continue;
    }
    grid.push_back(std::vector<char>());
    auto& Back = grid.back();
    for (const char c : line) {
      Back.push_back(c);
      if (c == '@') {
        robot_position.push_back({grid.size() - 1, Back.size() - 1});
      }
    }
  }
  // last one since no newline after finanl grid
  grids.push_back(grid);
  robot_positions.push_back(robot_position);

  for (int i = 0; i < grids.size(); ++i) {
    long long distances = 0;
    for (const auto& p : robot_positions[i]) {
      int min_dist = min_distance(grids[i], p);
      distances += min_dist;
    }
    ans *= distances;
  }

  std::cout << "Part 1: " << ans << '\n';
  return 0;
}

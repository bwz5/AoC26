#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

/*
 * Strategy for part 1:
 *
 * We do bfs where when we know what the value of a tile is we update it
 * in-place
 *
 * We know what the value of the corners and certain ones near obstructions are
 *
 * Each time we confirm what a tile is we push its neighbors
 *
 * continue until the queue is empty
 */

static std::unordered_map<char, int> cost;
static long long ans = 0;

using Grid = std::vector<std::vector<char>>;
using Tile = std::pair<int, int>;

static bool oob(int value, int bound) { return value < 0 || value >= bound; }

static void bfs(Grid& grid) {
  int M = grid.size();
  int N = grid[0].size();

  grid[0][0] = 'F';
  grid[M - 1][0] = 'L';
  grid[0][N - 1] = '7';
  grid[M - 1][N - 1] = 'J';

  std::queue<Tile> q;
  q.push({0, 0});
  q.push({M - 1, 0});
  q.push({0, N - 1});
  q.push({M - 1, N - 1});

  // find the tiles that have forced boundaries, update them in the grid, push
  // them to the queue

  for (int row = 0; row < M; ++row) {
    for (int col = 0; col < N; ++col) {
      //
    }
  }

  while (!q.empty()) {
  }
}

int main() {
  cost['|'] = 2;
  cost['-'] = 3;
  cost['F'] = 5;
  cost['7'] = 7;
  cost['L'] = 11;
  cost['J'] = 13;

  Grid grid;

  std::ifstream f("9_input.txt");
  std::string line;
  while (std::getline(f, line)) {
    grid.push_back(std::vector<char>());
    auto& v = grid.back();
    for (const char c : line) {
      v.push_back(c);
    }
  }

  std::cout << "Part 1: " << ans << std::endl;

  return 0;
}

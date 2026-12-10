#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using Graph = std::unordered_map<int, std::vector<int>>;

struct PairHash {
  template <typename T1, typename T2>
  std::size_t operator()(const std::pair<T1, T2>& p) const noexcept {
    std::size_t h1 = std::hash<T1>{}(p.first);
    std::size_t h2 = std::hash<T2>{}(p.second);

    // Bit-mixing formula inspired by boost::hash_combine
    return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
  }
};

int distance(Graph& graph, int from_node, int to_node) {
  int layer = 0;
  std::unordered_set<int> visited;
  std::queue<int> q;
  q.push(from_node);

  std::unordered_map<int, int> parent;
  int current_parent = -1;
  parent[from_node] = current_parent;

  while (!q.empty()) {
    int N = q.size();
    for (int i = 0; i < N; ++i) {
      int next = q.front();
      q.pop();

      if (next == to_node) {
        return layer;
      }

      for (const auto& neighbor : graph[next]) {
        if (!visited.contains(neighbor)) {
          parent[neighbor] = current_parent;
          visited.insert(neighbor);
          q.push(neighbor);
        }
      }
    }
    ++layer;
  }
  return layer;
}

void add_points(std::unordered_set<std::pair<int, int>, PairHash>& can,
                int dist_1, int dist_2, int dist_3) {
  const std::pair<int, int> coord_1 = {47, 30};
  const std::pair<int, int> coord_2 = {29, 59};
  const std::pair<int, int> coord_3 = {56, 35};

  std::unordered_set<std::pair<int, int>, PairHash> one;
  std::unordered_set<std::pair<int, int>, PairHash> two;
  std::unordered_set<std::pair<int, int>, PairHash> three;

  for (int x = -dist_1 + coord_1.first; x <= dist_1 + coord_1.first; ++x) {
    int hori = std::abs(coord_1.first -
                        x);  // how far we've gone in the horizontal direction
    one.insert({x, coord_1.second - dist_1 + hori});
    one.insert({x, coord_1.second + dist_1 - hori});
  }

  for (int x = -dist_2 + coord_2.first; x <= dist_2 + coord_2.first; ++x) {
    int hori = std::abs(coord_2.first -
                        x);  // how far we've gone in the horizontal direction
    two.insert({x, coord_2.second - dist_2 + hori});
    two.insert({x, coord_2.second + dist_2 - hori});
  }

  for (int x = -dist_3 + coord_3.first; x <= dist_3 + coord_3.first; ++x) {
    int hori = std::abs(coord_3.first -
                        x);  // how far we've gone in the horizontal direction
    three.insert({x, coord_3.second - dist_3 + hori});
    three.insert({x, coord_3.second + dist_3 - hori});
  }

  for (const auto& p : one) {
    if (two.contains(p) && three.contains(p)) {
      can.insert(p);
    }
  }
}

void calculate_2026(std::unordered_set<std::pair<int, int>, PairHash>& can,
                    int dist_1, int dist_2, int dist_3, int dist_4) {
  const std::pair<int, int> coord_1 = {60, 66};
  const std::pair<int, int> coord_2 = {20, 66};
  const std::pair<int, int> coord_3 = {20, 26};
  const std::pair<int, int> coord_4 = {60, 26};

  std::unordered_set<std::pair<int, int>, PairHash> one;
  std::unordered_set<std::pair<int, int>, PairHash> two;
  std::unordered_set<std::pair<int, int>, PairHash> three;
  std::unordered_set<std::pair<int, int>, PairHash> four;

  for (int x = -dist_1 + coord_1.first; x <= dist_1 + coord_1.first; ++x) {
    int hori = std::abs(coord_1.first -
                        x);  // how far we've gone in the horizontal direction
    one.insert({x, coord_1.second - dist_1 + hori});
    one.insert({x, coord_1.second + dist_1 - hori});
  }

  for (int x = -dist_2 + coord_2.first; x <= dist_2 + coord_2.first; ++x) {
    int hori = std::abs(coord_2.first -
                        x);  // how far we've gone in the horizontal direction
    two.insert({x, coord_2.second - dist_2 + hori});
    two.insert({x, coord_2.second + dist_2 - hori});
  }

  for (int x = -dist_3 + coord_3.first; x <= dist_3 + coord_3.first; ++x) {
    int hori = std::abs(coord_3.first -
                        x);  // how far we've gone in the horizontal direction
    three.insert({x, coord_3.second - dist_3 + hori});
    three.insert({x, coord_3.second + dist_3 - hori});
  }

  for (int x = -dist_4 + coord_4.first; x <= dist_4 + coord_4.first; ++x) {
    int hori = std::abs(coord_4.first -
                        x);  // how far we've gone in the horizontal direction
    four.insert({x, coord_4.second - dist_4 + hori});
    four.insert({x, coord_4.second + dist_4 - hori});
  }

  for (const auto& p : one) {
    if (two.contains(p) && three.contains(p) && four.contains(p)) {
      can.insert(p);
    }
  }
}

bool cartesian_distance(const std::pair<int, int>& a,
                        const std::pair<int, int>& b) {
  if (a.first == b.first) return std::abs(a.second - b.second) == 40;
  return std::abs(a.first - b.first) == 40;
}

int main() {
  std::ifstream f("6_input.txt");
  std::string line;

  Graph graph;

  // input processing
  while (f >> line) {
    int dash = line.find('-');
    int node = std::stoi(line.substr(0, dash));

    std::string connections = line.substr(dash + 1);
    std::stringstream ss(connections);

    std::string to_node;
    while (std::getline(ss, to_node, ',')) {
      // process the connection
      graph[node].push_back(std::stoi(to_node));

      graph[std::stoi(to_node)].push_back(node);
    }
  }

  int total_nodes = graph.size();
  // total is 1681 so each side length is 41

  // first, let's find which nodes are the corners
  std::vector<int> corners;
  for (const auto& [node, list] : graph) {
    if (list.size() == 2) {
      corners.push_back(node);
    }
  }

  /*
   * based on hand-calcs, I got
   *
   * 2 1
   * 3 4
   */
  // build the candidate sets for where corners could be relative to 1, 2, and 3
  std::unordered_set<std::pair<int, int>, PairHash> corner_1_points;
  std::unordered_set<std::pair<int, int>, PairHash> corner_2_points;
  std::unordered_set<std::pair<int, int>, PairHash> corner_3_points;
  std::unordered_set<std::pair<int, int>, PairHash> corner_4_points;

  // then, let's get the distance from each corner to points 1 2 and 3
  for (int i = 0; i < 4; ++i) {
    int dist_1 = distance(graph, corners[i], 1);
    int dist_2 = distance(graph, corners[i], 2);
    int dist_3 = distance(graph, corners[i], 3);

    switch (i) {
      case 0: {
        add_points(corner_1_points, dist_1, dist_2, dist_3);
        break;
      }
      case 1: {
        add_points(corner_2_points, dist_1, dist_2, dist_3);
        break;
      }
      case 2: {
        add_points(corner_3_points, dist_1, dist_2, dist_3);
        break;
      }
      case 3: {
        add_points(corner_4_points, dist_1, dist_2, dist_3);
        break;
      }
    }
  }

  // then find which ones are actually viable based on the 41x41 grid rule
  for (const auto& p1 : corner_1_points) {
    for (const auto& p2 : corner_2_points) {
      if (cartesian_distance(p1, p2)) {
        for (const auto& p3 : corner_3_points) {
          if (cartesian_distance(p2, p3)) {
            for (const auto& p4 : corner_4_points) {
              if (cartesian_distance(p3, p4) && cartesian_distance(p4, p1)) {
                std::cout << "Corner 1: " << p1.first << ',' << p1.second
                          << '\n';
                std::cout << "Corner 2: " << p2.first << ',' << p2.second
                          << '\n';
                std::cout << "Corner 3: " << p3.first << ',' << p3.second
                          << '\n';
                std::cout << "Corner 4: " << p4.first << ',' << p4.second
                          << '\n';
              }
            }
          }
        }
      }
    }
  }

  /*
    Corner 1: 60,66
    Corner 2: 20,66
    Corner 3: 20,26
    Corner 4: 60,26
   */

  int dist_1 = distance(graph, corners[0], 2026);
  int dist_2 = distance(graph, corners[1], 2026);
  int dist_3 = distance(graph, corners[2], 2026);
  int dist_4 = distance(graph, corners[3], 2026);

  std::cout << "Corner 1 to ID 2026: " << dist_1 << '\n';
  std::cout << "Corner 2 to ID 2026: " << dist_2 << '\n';
  std::cout << "Corner 3 to ID 2026: " << dist_3 << '\n';
  std::cout << "Corner 4 to ID 2026: " << dist_4 << '\n';

  // now we get the candidate points that intersect from all 4
  std::unordered_set<std::pair<int, int>, PairHash> can;
  calculate_2026(can, dist_1, dist_2, dist_3, dist_4);
  for (auto p : can) {
    std::cout << p.first << ',' << p.second << '\n';
  }

  return 0;
}

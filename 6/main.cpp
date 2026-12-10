#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// the node that has the smallest level-order traversal and 4 connections
/*
1 1 1 1 1
1 1 1 1 1
1 1 1 1 1
1 1 1 1 1
1 1 1 1 1
 */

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

int num_layers(Graph& graph, int node) {
  int layer = 0;
  std::unordered_set<int> visited;
  std::queue<int> q;
  q.push(node);
  while (!q.empty()) {
    int N = q.size();
    for (int i = 0; i < N; ++i) {
      int next = q.front();
      q.pop();

      for (const auto& neighbor : graph[next]) {
        if (!visited.contains(neighbor)) {
          visited.insert(neighbor);
          q.push(neighbor);
        }
      }
    }
    ++layer;
  }
  return layer;
}

int distance(Graph& graph, int from_node, int to_node) {
  int layer = 0;
  std::unordered_set<int> visited;
  std::queue<int> q;
  q.push(from_node);
  while (!q.empty()) {
    int N = q.size();
    for (int i = 0; i < N; ++i) {
      int next = q.front();
      q.pop();

      if (next == to_node) return layer;

      for (const auto& neighbor : graph[next]) {
        if (!visited.contains(neighbor)) {
          visited.insert(neighbor);
          q.push(neighbor);
        }
      }
    }
    ++layer;
  }
  return layer;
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

  int min_layers = std::numeric_limits<int>::max();
  int best_node = -1;

  // idea is that we get the max layer to reach a node
  // if it is further than the current highest we can just return int_max
  /*
  std::unordered_map<int, int> furthest_layer;
  for (const auto& [node, list] : graph) {
    if (list.size() == 4) {
      std::cout << "Computing: " << node << '\n';
      int candidate = num_layers(graph, node);
      if (candidate < min_layers) {
        min_layers = candidate;
        best_node = node;
      }
    }
  }

  std::cout << "Part 1: " << best_node << '\n';
  */

  std::cout << "1 to 2026: " << distance(graph, 1, 2026) << '\n';
  std::cout << "2 to 2026: " << distance(graph, 2, 2026) << '\n';
  std::cout << "3 to 2026: " << distance(graph, 3, 2026) << '\n';

  int dist_1 = distance(graph, 1, 2026);
  int dist_2 = distance(graph, 2, 2026);
  int dist_3 = distance(graph, 3, 2026);

  // now we generate a set of candidate points that could exist
  std::unordered_set<std::pair<int, int>, PairHash> id_1_points;
  std::unordered_set<std::pair<int, int>, PairHash> id_2_points;
  std::unordered_set<std::pair<int, int>, PairHash> id_3_points;

  std::pair<int, int> coord_1 = {47, 30};
  std::pair<int, int> coord_2 = {29, 59};
  std::pair<int, int> coord_3 = {56, 35};

  for (int x = -dist_1 + coord_1.first; x <= dist_1 + coord_1.first; ++x) {
    int hori = std::abs(coord_1.first -
                        x);  // how far we've gone in the horizontal direction
    id_1_points.insert({x, coord_1.second - dist_1 + hori});
    id_1_points.insert({x, coord_1.second + dist_1 - hori});
  }

  for (int x = -dist_2 + coord_2.first; x <= dist_2 + coord_2.first; ++x) {
    int hori = std::abs(coord_2.first -
                        x);  // how far we've gone in the horizontal direction
    id_2_points.insert({x, coord_2.second - dist_2 + hori});
    id_2_points.insert({x, coord_2.second + dist_2 - hori});
  }

  for (int x = -dist_3 + coord_3.first; x <= dist_3 + coord_3.first; ++x) {
    int hori = std::abs(coord_3.first -
                        x);  // how far we've gone in the horizontal direction
    id_3_points.insert({x, coord_3.second - dist_3 + hori});
    id_3_points.insert({x, coord_3.second + dist_3 - hori});
  }

  // now get the intersection of possible points where 2026 could be
  // smallest is set 2, so we go from there

  std::unordered_set<std::pair<int, int>, PairHash> candidates;
  for (const auto& p : id_2_points) {
    if (id_1_points.contains(p) && id_3_points.contains(p)) {
      candidates.insert(p);
    }
  }

  std::cout << "Possible solutions: \n";
  for (const auto& p : candidates) {
    std::cout << p.first << ' ' << p.second << '\n';
  }

  /*
   * now that we have the possible solutions, which one is correct?
   *
   */
  return 0;
}

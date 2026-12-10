#include <fstream>
#include <iostream>
#include <list>
#include <unordered_map>

struct Node {
  int x;
  int y;
};

using Graph = std::unordered_map<std::string, Node>;
using Connections = std::unordered_map<std::string, std::vector<std::string>>;

void parse_location(Graph& graph, std::string& line) {
  int is_at_pos = line.find(" is at ");
  std::string node_name = line.substr(0, is_at_pos);

  int comma_pos = line.find(',');
  int x = std::stoi(line.substr(is_at_pos + 7, comma_pos - is_at_pos - 7));
  int y = std::stoi(line.substr(comma_pos + 1));
  graph[node_name].x = x;
  graph[node_name].y = y;
}

bool parse_from(Graph& graph, std::string& line) {
  int is_pos = line.find(" is");
  std::string to_node = line.substr(0, is_pos);

  int comma_pos = line.find(',');
  int deltaX;
  if (line[is_pos + 4] == '+') {
    deltaX = std::stoi(line.substr(is_pos + 5, comma_pos - is_pos - 5));
  } else {
    deltaX = std::stoi(line.substr(is_pos + 5, comma_pos - is_pos - 5)) * -1;
  }
  int deltaY;
  if (line[comma_pos + 1] == '+') {
    deltaY = std::stoi(line.substr(comma_pos + 2));
  } else {
    deltaY = std::stoi(line.substr(comma_pos + 2)) * -1;
  }

  int from_pos = line.find("from ");
  std::string from_node = line.substr(from_pos + 5);

  if (!graph.contains(from_node) && graph.contains(to_node)) {
    graph[from_node].x = graph[to_node].x - deltaX;
    graph[from_node].y = graph[to_node].y - deltaY;
    return true;
  }
  if (graph.contains(from_node) && !graph.contains(to_node)) {
    graph[to_node].x = graph[from_node].x + deltaX;
    graph[to_node].y = graph[from_node].y + deltaY;
  }

  return false;
}

bool parse_between(Graph& graph, std::string& line) {
  int is_pos = line.find(" is");
  std::string middle_node = line.substr(0, is_pos);

  int between_pos = line.find("between");
  int and_pos = line.find(" and ");

  std::string node_a = line.substr(between_pos + 8, and_pos - between_pos - 8);
  std::string node_b = line.substr(and_pos + 5);

  if (!graph.contains(node_a) || !graph.contains(node_b)) return false;

  Node& n_a = graph[node_a];
  Node& n_b = graph[node_b];

  Node& n_m = graph[middle_node];

  n_m.x = (n_a.x + n_b.x) / 2;
  n_m.y = (n_a.y + n_b.y) / 2;

  return true;
}

int main() {
  std::ifstream f("7_input.txt");
  std::string line;
  Graph graph;

  std::list<std::string> lines;

  // get all instructions
  while (std::getline(f, line)) {
    lines.push_back(line);
  }

  // first pass to get the known locations
  auto it = lines.begin();
  while (it != lines.end()) {
    if ((*it).find("is at") != std::string::npos) {
      parse_location(graph, (*it));
      it = lines.erase(it);
      continue;
    }
    ++it;
  }

  while (!graph.contains("SHOVEL")) {
    it = lines.begin();
    while (it != lines.end()) {
      if ((*it).find("from") != std::string::npos) {
        if (parse_from(graph, (*it))) {
          it = lines.erase(it);
          continue;
        }
      } else if ((*it).find("between") != std::string::npos) {
        if (parse_between(graph, (*it))) {
          it = lines.erase(it);
          continue;
        }
      }
      ++it;
    }
  }

  Node& shovel = graph["SHOVEL"];
  std::cout << "Shovel location: \n" << shovel.x << ',' << shovel.y << '\n';

  // Part 2 we need to find X, but we have no idea where the surrounding nodes
  // are either

  // maybe we can try and just find the path first

  return 0;
}

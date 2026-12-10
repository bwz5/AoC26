#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Eigen/Dense"

// Note: I used AI to help me with the math

struct Equation {
  std::vector<std::pair<int, double>> terms;  // (column, coefficient)
  double rx;                                  // right hand side for x
  double ry;                                  // right hand side for y
};

std::unordered_map<std::string, int> idx;  // node name -> column
std::vector<std::string> names;            // column -> node name
std::vector<Equation> eqs;

// Returns the column for a node, giving it a new one the first time we see it.
int id(const std::string& name) {
  auto [it, inserted] = idx.try_emplace(name, static_cast<int>(names.size()));
  if (inserted) names.push_back(name);
  return it->second;
}

// "NAME is at x,y"  ->  NAME = (x, y)
void parse_location(const std::string& line) {
  size_t at = line.find(" is at ");
  std::string node = line.substr(0, at);
  size_t comma = line.find(',', at);
  int x = std::stoi(line.substr(at + 7));
  int y = std::stoi(line.substr(comma + 1));
  eqs.push_back({{{id(node), 1}}, double(x), double(y)});
}

// "TO is +dx,-dy from FROM"  ->  TO - FROM = (dx, dy)
// std::stoi already understands a leading '+' or '-'.
void parse_from(const std::string& line) {
  size_t is = line.find(" is ");
  std::string to = line.substr(0, is);
  size_t comma = line.find(',', is);
  int dx = std::stoi(line.substr(is + 4));
  int dy = std::stoi(line.substr(comma + 1));
  std::string from = line.substr(line.find(" from ") + 6);
  eqs.push_back({{{id(to), 1}, {id(from), -1}}, double(dx), double(dy)});
}

// "MID is between A and B"  ->  A + B - 2*MID = 0
void parse_between(const std::string& line) {
  size_t is = line.find(" is ");
  std::string mid = line.substr(0, is);
  size_t between = line.find("between ");
  size_t and_pos = line.find(" and ", between);
  std::string a = line.substr(between + 8, and_pos - between - 8);
  std::string b = line.substr(and_pos + 5);
  eqs.push_back({{{id(a), 1}, {id(b), 1}, {id(mid), -2}}, 0, 0});
}

int main(int argc, char** argv) {
  std::ifstream f(argc > 1 ? argv[1] : "7_input.txt");
  if (!f) {
    std::cerr << "could not open input\n";
    return 1;
  }

  // 1. Parse every line into an equation.
  std::string line;
  while (std::getline(f, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;

    if (line.find(" is at ") != std::string::npos) {
      parse_location(line);
    } else if (line.find(" from ") != std::string::npos) {
      parse_from(line);
    } else if (line.find(" between ") != std::string::npos) {
      parse_between(line);
    } else {
      std::cerr << "unrecognized line: " << line << '\n';
    }
  }

  // 2. Build A (E x N) and B (E x 2).
  const int E = static_cast<int>(eqs.size());
  const int N = static_cast<int>(names.size());

  Eigen::MatrixXd A = Eigen::MatrixXd::Zero(E, N);
  Eigen::MatrixXd B(E, 2);
  for (int r = 0; r < E; ++r) {
    for (auto [col, coef] : eqs[r].terms) A(r, col) += coef;
    B(r, 0) = eqs[r].rx;
    B(r, 1) = eqs[r].ry;
  }

  // 3. Solve A * P = B. P is N x 2: row i is node i's (x, y).
  Eigen::FullPivLU<Eigen::MatrixXd> lu(A);
  Eigen::MatrixXd P = lu.solve(B);
  Eigen::MatrixXd K = lu.kernel();  // directions the unknowns can still move

  // 4. Check that the equations agree with each other.
  double residual = (A * P - B).norm();
  if (residual > 1e-6) {
    std::cerr << "warning: equations conflict (residual " << residual
              << "), check the parsing\n";
  }

  // 5. A node is determined if no kernel direction can move it.
  auto determined = [&](int i) {
    return K.row(i).cwiseAbs().maxCoeff() < 1e-9;
  };

  std::cout << "rank " << lu.rank() << " of " << N << " nodes\n";
  for (int i = 0; i < N; ++i) {
    std::cout << names[i] << ": ";
    if (determined(i)) {
      std::cout << std::lround(P(i, 0)) << ',' << std::lround(P(i, 1)) << '\n';
    } else {
      std::cout << "undetermined\n";
    }
  }

  for (const std::string target : {"SHOVEL", "X"}) {
    auto it = idx.find(target);
    if (it == idx.end()) continue;
    int i = it->second;
    std::cout << '\n' << target << ": ";
    if (determined(i)) {
      std::cout << std::lround(P(i, 0)) << ',' << std::lround(P(i, 1)) << '\n';
    } else {
      std::cout << "not enough information\n";
    }
  }

  return 0;
}

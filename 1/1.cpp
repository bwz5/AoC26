#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

int main() {
  std::fstream f("1_input.txt");

  std::unordered_map<int, int> m;
  int i;
  while (f >> i) {
    m[i]++;
  }

  std::priority_queue<std::pair<int, int>> p;
  std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
                      std::greater<>>
      p2;
  for (auto [num, freq] : m) {
    p.push({freq, num});
    p2.push({freq, num});
  }

  int n1 = p.top().second;
  p.pop();
  int n2 = p.top().second;
  p.pop();
  int n3 = p.top().second;

  int m1 = p2.top().second;
  p2.pop();

  int m2 = p2.top().second;
  p2.pop();

  int m3 = p2.top().second;
  p2.pop();

  std::cout << "Part 1: " << n1 * n2 * n3 << '\n';
  std::cout << "Part 2: " << m1 * m2 * m3 << '\n';

  return 0;
}

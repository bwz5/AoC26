#include <cstdint>
#include <deque>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

int main() {
  std::unordered_map<char, uint8_t> m;
  m['r'] = 0;
  m['o'] = 1;
  m['y'] = 2;
  m['g'] = 3;
  m['b'] = 4;
  m['v'] = 5;

  std::ifstream f("2_input.txt");
  std::string code;
  std::getline(f, code);
  int N = code.length();

  char current = 'r';
  int dist = 0;

  for (int i = 0; i < N; ++i) {
    if (m[current] < m[code[i]]) {
      dist += (m[code[i]] - m[current]);
    } else {
      dist += (6 - m[current] + m[code[i]]);
    }
    current = code[i];
  }
  std::cout << "Part 1: " << dist << '\n';

  // Part 2
  std::unordered_map<char, int> freq;
  for (int i = 0; i < N; ++i) {
    freq[code[i]]++;
  }

  std::string ls = "rvbyo";  // my input doesn't have g
  dist = 0;

  for (int i = 0; i < ls.length(); ++i) {
    dist += 6 * freq[ls[i]];
    if (i != ls.length() - 1) {
      // then we have somewhere to go to
      dist += (((m[ls[i + 1]] - m[ls[i]]) % 6) + 6) % 6;
      freq[ls[i + 1]]--;
    }
  }

  std::cout << "Part 2: " << dist << '\n';
  return 0;
}

#include <deque>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
void print_deque(const std::deque<char>& d) {
  for (const char c : d) {
    std::cout << c;
  }
  std::cout << '\n';
}

int main() {
  std::ifstream f("8_input.txt");
  std::string line;
  std::getline(f, line);
  std::string seed_name = line.substr(6);

  std::getline(f, line);

  int start_index = 1387 - 1;
  int password_length = 16;

  std::deque<char> d;

  for (const char c : seed_name) {
    d.push_back(c);
  }

  int N = 1;
  while (d.size() < start_index + password_length + 1) {
    auto first = std::make_reverse_iterator(d.begin() - 1 + 2 * N);
    auto last = std::make_reverse_iterator(d.begin() - 1 + N);
    d.insert(d.end(), first, last);
    ++N;
  }

  for (int i = start_index; i < start_index + password_length; ++i) {
    std::cout << d[i];
  }
  std::cout << std::endl;

  // for part 2, we could do the following:
  // store which index

  return 0;
}

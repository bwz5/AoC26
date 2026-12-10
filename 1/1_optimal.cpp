#include <fstream>
#include <iostream>
#include <list>
#include <unordered_map>

struct id_info {
  std::list<std::list<int>>::iterator frequency_it;
  std::list<int>::iterator bucket_it;

  id_info(std::list<std::list<int>>::iterator _f, std::list<int>::iterator _b)
      : frequency_it(_f), bucket_it(_b) {}
};

int main() {
  std::list<std::list<int>> buckets;
  std::unordered_map<int, id_info> id_infos;

  // insert the frequency 1 bucket
  buckets.push_back(std::list<int>());

  std::ifstream f("1_input.txt");

  int i;
  while (f >> i) {
    // case in which we've never seen this number before
    if (!id_infos.contains(i)) {
      auto frequency_it = buckets.begin();
      auto bucket_it = frequency_it->insert(frequency_it->begin(), i);
      id_infos.try_emplace(i, frequency_it, bucket_it);
      continue;
    }

    // case in which we have seen this number before
    auto frequency_it = id_infos.at(i).frequency_it;
    auto bucket_it = id_infos.at(i).bucket_it;

    // case in which we have to make a new bucket
    if (std::next(frequency_it) == buckets.end()) {
      buckets.push_back(std::list<int>());
    }
    frequency_it->erase(bucket_it);

    auto next_bucket = std::next(frequency_it);
    auto new_bucket_it = next_bucket->insert(next_bucket->begin(), i);
    id_infos.at(i) = id_info(next_bucket, new_bucket_it);
  }

  // now get the top 3
  int received = 0;
  long long product = 1;

  for (auto it = buckets.rbegin(); it != buckets.rend() && received < 3; ++it) {
    for (auto it2 = it->begin(); it2 != it->end() && received < 3; ++it2) {
      received++;
      product *= (*it2);
    }
  }

  std::cout << "Part 1: " << product << '\n';

  received = 0;
  product = 1;

  for (auto it = buckets.begin(); it != buckets.end() && received < 3; ++it) {
    for (auto it2 = it->begin(); it2 != it->end() && received < 3; ++it2) {
      received++;
      product *= (*it2);
    }
  }

  std::cout << "Part 2: " << product << '\n';
  return 0;
}

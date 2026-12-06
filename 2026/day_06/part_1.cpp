#include <cassert>
import std;

int solve(std::unordered_map<int, std::vector<int>> const &conns, int n, int id,
          int pa, int pb) {
  if (n == 0) {
    return id;
  }

  std::vector<int> next = conns.at(id);
  std::erase(next, pa);
  std::erase(next, pb);

  assert(next.size() == 2);

  int next_id;
  for (int aid : conns.at(next[0])) {
    if (aid != id and std::ranges::contains(conns.at(aid), next[1])) {
      next_id = aid;
      break;
    }
  }

  return solve(conns, n - 1, next_id, next[0], next[1]);
}

int main() {
  std::unordered_map<int, std::vector<int>> conns;
  while (true) {
    int id;
    std::cin >> id;
    if (not std::cin) {
      break;
    }
    std::cin.ignore(); // "-"

    do {
      int id1;
      std::cin >> id1;
      conns[id].push_back(id1);
      conns[id1].push_back(id);
    } while (std::cin.get() == ',');
  }

  auto const n = static_cast<int>(std::sqrt(conns.size()));
  assert(n * n == conns.size());

  int id;
  for (auto &[k, vs] : conns) {
    if (vs.size() == 2) {
      id = k;
      break;
    }
  }
  std::println("{}", solve(conns, n / 2, id, -1, -1));
}

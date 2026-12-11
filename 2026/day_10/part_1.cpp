import std;

int main() {
  std::vector<std::vector<std::string>> mtxs;
  while (true) {
    std::vector<std::string> mtx;
    while (true) {
      std::string row;
      std::getline(std::cin, row);
      if (not std::cin or row.empty()) {
        break;
      }
      mtx.push_back(std::move(row));
    }
    if (not std::cin) {
      break;
    }
    mtxs.push_back(std::move(mtx));
  }

  unsigned long long prod = 1;
  for (auto &mtx : mtxs) {
    unsigned long long sum = 0;
    for (int i = 0; i < mtx.size(); ++i) {
      for (int j = 0; j < mtx[i].size(); ++j) {
        if (mtx[i][j] != '@') {
          continue;
        }

        std::queue<std::tuple<int, int, int>> q;
        q.push({i, j, 0});

        std::set<std::pair<int, int>> seen;
        while (not q.empty()) {
          auto [i, j, c] = q.front();
          q.pop();

          if (i < 0 or i >= mtx.size() or j < 0 or j >= mtx[i].size()) {
            continue;
          }

          if (not seen.insert({i, j}).second) {
            continue;
          }

          if (mtx[i][j] == 'S') {
            sum += c;
            break;
          }

          if (mtx[i][j] == '#') {
            continue;
          }

          q.push({i + 1, j, c + 1});
          q.push({i - 1, j, c + 1});
          q.push({i, j + 1, c + 1});
          q.push({i, j - 1, c + 1});
        }
      }
    }
    std::println("{}", sum);
    prod *= sum;
  }

  std::println("{}", prod);
}

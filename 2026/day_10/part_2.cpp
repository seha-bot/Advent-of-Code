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
    std::vector<std::pair<int, int>> robots;
    auto const max = std::numeric_limits<int>::max();
    std::vector distances(mtx.size(), std::vector(mtx[0].size(), max));
    for (int i = 0; i < mtx.size(); ++i) {
      for (int j = 0; j < mtx[i].size(); ++j) {
        if (mtx[i][j] == '@') {
          robots.push_back({i, j});
        }
        if (mtx[i][j] == 'S') {
          std::queue<std::tuple<int, int, int>> q;
          q.push({i, j, 0});
          while (not q.empty()) {
            auto [i, j, c] = q.front();
            q.pop();

            if (mtx[i][j] == '#' or c >= distances[i][j]) {
              continue;
            }
            distances[i][j] = c;

            q.push({i + 1, j, c + 1});
            q.push({i - 1, j, c + 1});
            q.push({i, j + 1, c + 1});
            q.push({i, j - 1, c + 1});
          }
        }
      }
    }

    unsigned long long sum = 0;
    std::set<std::vector<std::pair<int, int>>> seen;
    using T = std::pair<std::vector<std::pair<int, int>>, int>;
    auto compare = [&distances](T const &a, T const &b) -> bool {
      auto &[ra, ca] = a;
      auto &[rb, cb] = b;
      int sa = 0, sb = 0;
      for (int i = 0; i < ra.size(); i++) {
        auto [ia, ja] = ra[i];
        auto [ib, jb] = rb[i];
        sa = std::max(sa, distances[ia][ja]);
        sb = std::max(sb, distances[ib][jb]);
      }
      return sa + ca > sb + cb;
    };
    std::priority_queue<T, std::vector<T>, decltype(compare)> q(compare);
    q.push({std::move(robots), 0});
    while (not q.empty()) {
      auto [robots, c] = q.top();
      q.pop();

      if (not seen.insert(robots).second) {
        continue;
      }

      if (std::ranges::all_of(robots, [&mtx](auto p) {
            return mtx[p.first][p.second] == 'S';
          })) {
        sum = c;
        break;
      }

      std::pair<int, int> ds[] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
      for (auto [di, dj] : ds) {
        auto rs = robots;
        for (auto &[ri, rj] : rs) {
          if (mtx[ri + di][rj + dj] != '#') {
            ri += di;
            rj += dj;
          }
        }
        if (rs == robots) {
          continue;
        }
        q.push({std::move(rs), c + 1});
      }
    }

    std::println("{}", sum);
    prod *= sum;
  }

  std::println("{}", prod);
}

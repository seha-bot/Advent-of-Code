import std;

int main() {
  std::vector<std::pair<int, int>> coords;
  for (int y = 0;; ++y) {
    std::string row;
    std::getline(std::cin, row);
    if (not std::cin) {
      break;
    }
    for (int x = 0; x < row.size(); ++x) {
      if (row[x] == '#') {
        coords.push_back({x, y});
      }
    }
  }

  auto dist = [](std::pair<int, int> a, std::pair<int, int> b) {
    return std::abs(a.first - b.first) + std::abs(a.second - b.second);
  };

  auto const ds = [&coords, &dist] {
    std::map<std::pair<int, int>, std::vector<int>> ds;
    for (int i = 0; i < coords.size(); ++i) {
      for (int j = i + 1; j < coords.size(); ++j) {
        int const d = dist(coords[i], coords[j]);
        ds[{d, i}].push_back(j);
      }
    }
    return ds;
  }();

  int cnt = 0;
  for (int i = 0; i < coords.size(); ++i) {
    for (int j = i + 1; j < coords.size(); ++j) {
      int const dist_ij = dist(coords[i], coords[j]);

      auto it1 = ds.find({dist_ij, i});
      if (it1 == ds.end()) {
        continue;
      }

      for (int k : it1->second) {
        if (k <= j) {
          continue;
        }
        int const ldist_jk = dist(coords[j], coords[k]);

        auto it2 = ds.find({ldist_jk, i});
        if (it2 == ds.end()) {
          continue;
        }

        for (int l : it2->second) {
          if (l <= k) {
            continue;
          }

          if (dist_ij == dist(coords[j], coords[l]) and
              dist_ij == dist(coords[k], coords[l])) {
            std::println("found {} {} {} {} {}", i, j, k, l, dist_ij);
            cnt += 1;
          }
        }
      }
    }
  }

  std::println("{}", cnt);
}

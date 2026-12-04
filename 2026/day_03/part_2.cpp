import std;

int main() {
  std::vector<std::pair<int, int>> coords;
  int y = 0;
  while (true) {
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
    y += 1;
  }

  auto dist = [](std::pair<int, int> a, std::pair<int, int> b) {
    return std::abs(a.first - b.first) + std::abs(a.second - b.second);
  };

  int cnt = 0;
  for (int i = 0; i < coords.size(); ++i) {
    for (int j = i + 1; j < coords.size(); ++j) {
      int const dist_ij = dist(coords[i], coords[j]);
      for (int k = j + 1; k < coords.size(); ++k) {
        int const dist_ik = dist(coords[i], coords[k]);
        int const ldist_jk = dist(coords[j], coords[k]);
        if (dist_ij != dist_ik) {
          continue;
        }

        for (int l = k + 1; l < coords.size(); ++l) {
          int const dist_jl = dist(coords[j], coords[l]);
          int const dist_kl = dist(coords[k], coords[l]);
          int const ldist_il = dist(coords[i], coords[l]);
          if (dist_ij != dist_jl or dist_ij != dist_kl or
              ldist_jk != ldist_il) {
            continue;
          }

          std::println("found {} {} {} {} {}", i, j, k, l, dist_ij);
          cnt += 1;
        }
      }
    }
  }

  std::println("{}", cnt);
}

import std;

void solve(std::unordered_map<int, std::vector<int>> const &conns, int i, int j,
           std::vector<std::vector<int>> &mtx) {
  if (i == 0 and j == 0) {
    for (auto &[k, vs] : conns) {
      if (vs.size() == 2) {
        mtx[i][j] = k;
        return solve(conns, i, j + 1, mtx);
      }
    }
  }

  if (i == 0 and j < mtx[0].size() - 1) {
    int prev_id = mtx[i][j - 1];
    auto neigh = conns.at(prev_id);
    std::erase_if(neigh, [&](int id) { return conns.at(id).size() != 3; });
    if (j > 1) {
      std::erase_if(neigh, [&](int id) { return id == mtx[i][j - 2]; });
    }

    mtx[i][j] = neigh[0];
    return solve(conns, i, j + 1, mtx);
  }

  if (i == 0 and j == mtx[0].size() - 1) {
    int prev_id = mtx[i][j - 1];
    auto neigh = conns.at(prev_id);
    std::erase_if(neigh, [&](int id) { return conns.at(id).size() != 2; });
    mtx[i][j] = neigh[0];
    return solve(conns, i + 1, 0, mtx);
  }

  if (i < mtx.size() - 1 and j == 0) {
    int a_id = mtx[i - 1][j];
    int b_id = mtx[i - 1][j + 1];
    auto neigh = conns.at(a_id);
    std::erase(neigh, b_id);
    if (i > 1) {
      std::erase(neigh, mtx[i - 2][j]);
    }
    mtx[i][j] = neigh[0];
    return solve(conns, i, j + 1, mtx);
  }

  if (i < mtx.size() - 1 and j < mtx[0].size() - 1) {
    int a_id = mtx[i - 1][j];
    int b_id = mtx[i][j - 1];
    auto neigh = conns.at(a_id);
    std::erase_if(neigh, [&](int id) {
      return not std::ranges::contains(conns.at(b_id), id) or
             id == mtx[i - 1][j - 1];
    });
    mtx[i][j] = neigh[0];
    return solve(conns, i, j + 1, mtx);
  }

  if (i < mtx.size() - 1 and j == mtx[0].size() - 1) {
    int a_id = mtx[i - 1][j];
    int b_id = mtx[i][j - 1];
    auto neigh = conns.at(a_id);
    std::erase_if(neigh, [&](int id) {
      return not std::ranges::contains(conns.at(b_id), id) or
             id == mtx[i - 1][j - 1];
    });
    mtx[i][j] = neigh[0];
    return solve(conns, i + 1, 0, mtx);
  }

  if (i == mtx.size() - 1 and j == 0) {
    int prev_id = mtx[i - 1][j];
    auto neigh = conns.at(prev_id);
    std::erase_if(neigh, [&](int id) { return conns.at(id).size() != 2; });
    mtx[i][j] = neigh[0];
    return solve(conns, i, j + 1, mtx);
  }

  if (i == mtx.size() - 1 and j < mtx[0].size() - 1) {
    int a_id = mtx[i - 1][j];
    int b_id = mtx[i][j - 1];
    auto neigh = conns.at(a_id);
    std::erase_if(neigh, [&](int id) {
      return not std::ranges::contains(conns.at(b_id), id) or
             id == mtx[i - 1][j - 1];
    });
    mtx[i][j] = neigh[0];
    return solve(conns, i, j + 1, mtx);
  }

  if (i == mtx.size() - 1 and j == mtx[0].size() - 1) {
    int prev_id = mtx[i - 1][j];
    auto neigh = conns.at(prev_id);
    std::erase_if(neigh, [&](int id) { return conns.at(id).size() != 2; });
    mtx[i][j] = neigh[0];
    return;
  }
}

std::vector<std::vector<int>>
transpose(std::vector<std::vector<int>> const &mtx) {
  std::vector<std::vector<int>> out(mtx[0].size(),
                                    std::vector<int>(mtx.size()));
  for (int i = 0; i < mtx.size(); ++i) {
    for (int j = 0; j < mtx[i].size(); ++j) {
      out[j][i] = mtx[i][j];
    }
  }
  return out;
}

std::vector<std::vector<int>> rotl90(std::vector<std::vector<int>> const &mtx) {
  std::vector<std::vector<int>> out = mtx;
  for (int i = 0, rj = 0; i < mtx.size(); ++i, ++rj) {
    for (int j = 0, ri = mtx.size() - 1; j < mtx[i].size(); ++j, --ri) {
      out[ri][rj] = mtx[i][j];
    }
  }
  return out;
}

std::pair<int, int> find(std::vector<std::vector<int>> const &mtx, int x) {
  for (int i = 0; i < mtx.size(); ++i) {
    for (int j = 0; j < mtx[i].size(); ++j) {
      if (mtx[i][j] == x) {
        return {i, j};
      }
    }
  }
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
  std::println("n = {}", n);

  std::vector<std::vector<int>> mtx(n, std::vector<int>(n));
  solve(conns, 0, 0, mtx);

  for (int r = 0; r < 4; r++) {
    for (int t = 0; t < 2; t++) {
      auto [x1, y1] = find(mtx, 1);
      int dx1 = 47 - x1, dy1 = 30 - y1;

      auto [x2, y2] = find(mtx, 2);
      int dx2 = 29 - x2, dy2 = 59 - y2;

      auto [x3, y3] = find(mtx, 3);
      int dx3 = 56 - x3, dy3 = 35 - y3;

      if (dx1 == dx2 and dx2 == dx3 and dy1 == dy2 and dy2 == dy3) {
        std::println("found!");
        auto [x4, y4] = find(mtx, 2026);
        std::println("{},{}", x4 + dx1, y4 + dy1);
        // for (auto &r : mtx) {
        //   for (int x : r) {
        //     std::cout << std::setw(5) << x;
        //   }
        //   std::println();
        // }
        return 0;
      }
      mtx = transpose(mtx);
    }
    mtx = rotl90(mtx);
  }
  std::println("not found!");

  // for (auto &r : mtx) {
  //   for (int x : r) {
  //     std::print("{} ", x);
  //   }
  //   std::println();
  // }

  // auto t = rotl90(mtx);
  // for (auto &r : t) {
  //   for (int x : r) {
  //     std::print("{} ", x);
  //   }
  //   std::println();
  // }
}

// 2 5 7
// 9 6 8
// 4 1 3

// 4--9--2
// |  |  |
// 1--6--5
// |  |  |
// 3--8--7

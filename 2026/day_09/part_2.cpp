import std;

bool follow(std::vector<std::string> &mtx, int i, int j, int pi, int pj, int si,
            int sj, bool first) {
  if (i < 0 or j < 0 or i >= mtx.size() or j >= mtx[0].size()) {
    return false;
  }

  if (not first and i == si and j == sj) {
    return true;
  }

  switch (mtx[i][j]) {
  case '-':
    if (j - 1 == pj) {
      return follow(mtx, i, j + 1, i, j, si, sj, false);
    } else {
      return follow(mtx, i, j - 1, i, j, si, sj, false);
    }
  case '|':
    if (i - 1 == pi) {
      return follow(mtx, i + 1, j, i, j, si, sj, false);
    } else {
      return follow(mtx, i - 1, j, i, j, si, sj, false);
    }
  case 'F':
    if (i + 1 == pi) {
      return follow(mtx, i, j + 1, i, j, si, sj, false);
    } else {
      return follow(mtx, i + 1, j, i, j, si, sj, false);
    }
  case 'J':
    if (i - 1 == pi) {
      return follow(mtx, i, j - 1, i, j, si, sj, false);
    } else {
      return follow(mtx, i - 1, j, i, j, si, sj, false);
    }
  case '7':
    if (i + 1 == pi) {
      return follow(mtx, i, j - 1, i, j, si, sj, false);
    } else {
      return follow(mtx, i + 1, j, i, j, si, sj, false);
    }
  case 'L':
    if (i - 1 == pi) {
      return follow(mtx, i, j + 1, i, j, si, sj, false);
    } else {
      return follow(mtx, i - 1, j, i, j, si, sj, false);
    }
  }
  return false;
}

int gcnt = 0;

bool solve(std::vector<std::string> &mtx, int i, int j) {
start:
  int const m = mtx.size(), n = mtx.at(0).size();
  auto at = [&](int i, int j) {
    if (i < 0 or i >= m or j < 0 or j >= n) {
      return '#';
    }
    return mtx[i][j];
  };

  if (j == n) {
    i = i + 1;
    j = 0;
    goto start;
    // return solve(mtx, i + 1, 0);
  }

  if (i == m) {
    return true;
  }

  if (mtx[i][j] != '.') {
    j = j + 1;
    goto start;
    // return solve(mtx, i, j + 1);
  }

  std::bitset<6> can = 0b111111;
  {
    bool left =
        at(i, j - 1) == '-' or at(i, j - 1) == 'F' or at(i, j - 1) == 'L';
    bool up = at(i - 1, j) == '|' or at(i - 1, j) == 'F' or at(i - 1, j) == '7';
    bool down =
        at(i + 1, j) == '|' or at(i + 1, j) == 'L' or at(i + 1, j) == 'J';
    bool right =
        at(i, j + 1) == '-' or at(i, j + 1) == '7' or at(i, j + 1) == 'J';

    if (left) {
      can.reset(4); // '|'
      can.reset(3); // 'F'
      can.reset(2); // 'L'
    }
    if (up) {
      can.reset(5); // '-'
      can.reset(3); // 'F'
      can.reset(1); // '7'
    }
    if (down) {
      can.reset(5); // '-'
      can.reset(2); // 'L'
      can.reset(0); // 'J'
    }
    if (right) {
      can.reset(4); // '|'
      can.reset(1); // '7'
      can.reset(0); // 'J'
    }
  }
  {
    bool left = at(i, j - 1) == '#' or at(i, j - 1) == '|' or
                at(i, j - 1) == 'J' or at(i, j - 1) == '7';
    bool up = at(i - 1, j) == '#' or at(i - 1, j) == '-' or
              at(i - 1, j) == 'L' or at(i - 1, j) == 'J';
    bool down = at(i + 1, j) == '#' or at(i + 1, j) == '-' or
                at(i + 1, j) == 'F' or at(i + 1, j) == '7';
    bool right = at(i, j + 1) == '#' or at(i, j + 1) == '|' or
                 at(i, j + 1) == 'L' or at(i, j + 1) == 'F';

    if (left) {
      can.reset(5); // '-'
      can.reset(0); // 'J'
      can.reset(1); // '7'
    }
    if (up) {
      can.reset(4); // '|'
      can.reset(0); // 'J'
      can.reset(2); // 'L'
    }
    if (down) {
      can.reset(4); // '|'
      can.reset(3); // 'F'
      can.reset(1); // '7'
    }
    if (right) {
      can.reset(5); // '-'
      can.reset(3); // 'F'
      can.reset(2); // 'L'
    }
  }

  if (can.count() == 0) {
    return false;
  }

  gcnt -= 1;
  char data[] = {'J', '7', 'L', 'F', '|', '-'};
  for (int k = 0; k < 6; ++k) {
    if (not can[k]) {
      continue;
    }
    mtx[i][j] = data[k];

    if (gcnt != 0 and follow(mtx, i, j, -100, -100, i, j, true)) {
      continue;
    }

    if (solve(mtx, i, j + 1)) {
      return true;
    }
  }

  mtx[i][j] = '.';
  gcnt += 1;
  return false;
}

int main() {
  std::vector<std::string> mtx;
  while (true) {
    std::string row;
    std::getline(std::cin, row);
    if (not std::cin) {
      break;
    }
    mtx.push_back(std::move(row));
  }

  int const m = mtx.size(), n = mtx.at(0).size();

  auto at = [&](int i, int j) {
    if (i < 0 or i >= m or j < 0 or j >= n) {
      return '#';
    }
    return mtx[i][j];
  };

  while (true) {
    bool did_something = false;
    for (int i = 0; i < m; ++i) {
      for (int j = 0; j < n; ++j) {
        if (at(i, j) != '.') {
          continue;
        }

        {
          bool left =
              at(i, j - 1) == '-' or at(i, j - 1) == 'F' or at(i, j - 1) == 'L';
          bool up =
              at(i - 1, j) == '|' or at(i - 1, j) == 'F' or at(i - 1, j) == '7';
          bool down =
              at(i + 1, j) == '|' or at(i + 1, j) == 'L' or at(i + 1, j) == 'J';
          bool right =
              at(i, j + 1) == '-' or at(i, j + 1) == '7' or at(i, j + 1) == 'J';

          if (left and up) {
            mtx[i][j] = 'J';
            did_something = true;
          } else if (left and down) {
            mtx[i][j] = '7';
            did_something = true;
          } else if (left and right) {
            mtx[i][j] = '-';
            did_something = true;
          } else if (up and down) {
            mtx[i][j] = '|';
            did_something = true;
          } else if (up and right) {
            mtx[i][j] = 'L';
            did_something = true;
          } else if (down and right) {
            mtx[i][j] = 'F';
            did_something = true;
          }
        }

        {
          bool left = at(i, j - 1) == '#' or at(i, j - 1) == '|' or
                      at(i, j - 1) == 'J' or at(i, j - 1) == '7';
          bool up = at(i - 1, j) == '#' or at(i - 1, j) == '-' or
                    at(i - 1, j) == 'L' or at(i - 1, j) == 'J';
          bool down = at(i + 1, j) == '#' or at(i + 1, j) == '-' or
                      at(i + 1, j) == 'F' or at(i + 1, j) == '7';
          bool right = at(i, j + 1) == '#' or at(i, j + 1) == '|' or
                       at(i, j + 1) == 'L' or at(i, j + 1) == 'F';

          if (left and up) {
            mtx[i][j] = 'F';
            did_something = true;
          } else if (left and down) {
            mtx[i][j] = 'L';
            did_something = true;
          } else if (left and right) {
            mtx[i][j] = '|';
            did_something = true;
          } else if (up and down) {
            mtx[i][j] = '-';
            did_something = true;
          } else if (up and right) {
            mtx[i][j] = '7';
            did_something = true;
          } else if (down and right) {
            mtx[i][j] = 'J';
            did_something = true;
          }
        }
      }
    }

    if (not did_something) {
      break;
    }
  }

  for (int i = 0; i < m; ++i) {
    for (int j = 0; j < n; ++j) {
      gcnt += mtx[i][j] == '.';
    }
  }

  if (not solve(mtx, 0, 0)) {
    std::println("oh no...");
    return 0;
  }

  for (auto &r : mtx) {
    for (auto x : r) {
      std::print("{}", x);
    }
    std::println();
  }

  unsigned long long sum = 0;
  std::unordered_map<char, unsigned long long> prices{
      {'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};
  for (int i = 0; i < m; ++i) {
    for (int j = 0; j < n; ++j) {
      auto it = prices.find(mtx[i][j]);
      if (it != prices.end()) {
        sum += it->second * (1 + i + j * 1000);
      }
    }
  }
  std::println("{}", sum);
}

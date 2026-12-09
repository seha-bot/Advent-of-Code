import std;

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

  for (auto &r : mtx) {
    for (auto x : r) {
      std::print("{}", x);
    }
    std::println();
  }

  long long sum = 0;
  std::unordered_map<char, long long> prices{{'|', 2}, {'-', 3},  {'F', 5},
                                             {'7', 7}, {'L', 11}, {'J', 13}};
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

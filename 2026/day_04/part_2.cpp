import std;

int main() {
  std::string row;
  while (true) {
    std::string row1;
    std::getline(std::cin, row1);
    if (not std::cin) {
      break;
    }
    row += row1;
  }

  int sum = 0;
  for (int i = 1;; ++i) {
    bool is_done = [&] {
      for (int j = 0; j < i; ++j) {
        char sj = row[j];
        for (int k = j + i; k < row.size(); k += i) {
          if (sj == '?' and row[k] != '?') {
            sj = row[k];
          } else if (row[k] != '?' and sj != row[k]) {
            return false;
          }
        }
      }
      sum += i;
      return true;
    }();

    if (is_done) {
      break;
    }
  }

  std::println("{}", sum);
}

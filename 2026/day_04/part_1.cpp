import std;

int main() {
  int sum = 0;

  while (true) {
    std::string row;
    std::getline(std::cin, row);
    if (not std::cin) {
      break;
    }

    int summy = 0;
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
        summy += i;
        return true;
      }();

      if (is_done) {
        break;
      }
    }

    std::println("for {}, got {}", row, summy);
    sum += summy;
  }

  std::println("{}", sum);
}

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
      std::string s = row;

      for (int j = 0; j < i; ++j) {
        for (int k = j + i; k < s.size(); k += i) {
          if (s[j] == '?' and s[k] == '?') {
          } else if (s[j] == '?') {
            s[j] = s[k];
          } else if (s[k] == '?') {
            s[k] = s[j];
          }
          if (s[j] != s[k]) {
            goto next;
          }
        }
      }
      summy += i;
      break;
    next:
    }

    std::println("for {}, got {}", row, summy);
    sum += summy;
  }

  std::println("{}", sum);
}

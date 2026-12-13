import std;

int main() {
  long long acc = 2026;
  while (true) {
    {
      std::string s;
      std::cin >> s; // "acc"
      if (not std::cin) {
        break;
      }
    }

    bool is_add;
    long long x;

    auto apply = [&]() {
      if (is_add) {
        acc += x;
      } else {
        acc = x - acc;
      }
    };

    std::cin.ignore(3); // " = "
    if (std::cin.peek() == 'a') {
      std::cin.ignore(6); // "acc + ";
      std::cin >> x;
      is_add = true;
    } else {
      std::cin >> x;
      std::cin.ignore(6); // " - acc";
      is_add = false;
    }

    if (std::cin.peek() == ' ') {
      bool is_less;
      std::cin.ignore(8); // " if acc "
      if (std::cin.peek() == '<') {
        is_less = true;
      } else {
        is_less = false;
      }
      std::cin.ignore(1); // "<" or ">"

      long long y;
      std::cin >> y;

      if (is_less and acc < y) {
        apply();
      } else if (not is_less and acc > y) {
        apply();
      }
    } else {
      apply();
    }
  }

  std::println("{}", acc);
}

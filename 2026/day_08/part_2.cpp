import std;

std::int64_t fuck(std::int64_t n, std::int64_t i) {
  while (i >= n) {
    std::int64_t s = 0, e = 10'000'000'000;
    while (s < e) {
      std::int64_t m = s + (e - s) / 2;
      if (m * (m + 1) / 2 < i - n) {
        s = m + 1;
      } else {
        e = m;
      }
    }

    if (s * (s + 1) / 2 > i - n) {
      s -= 1;
    }

    std::int64_t s_i = i - n - s * (s + 1) / 2;
    i = s + s - s_i;
  }
  return i;
}

int main() {
  std::cin.ignore(6); // "Seed: "
  std::string seed;
  std::cin >> seed;
  std::cin.ignore(17); // "\nPassword start: "
  std::int64_t start;
  std::cin >> start;
  std::cin.ignore(18); // "\nPassword length: "
  std::int64_t length;
  std::cin >> length;

  for (std::int64_t i = 0; i < length; ++i) {
    std::print("{}",
               seed[fuck(seed.size(), i + start - 1 + 100'000'000'000'000LL)]);
  }
  std::println();
}

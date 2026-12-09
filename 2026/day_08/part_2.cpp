import std;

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

  auto const n = static_cast<std::int64_t>(seed.size());
  for (std::int64_t j = 0; j < length; ++j) {
    auto i = j + start - 1 + 100'000'000'000'000LL;
    while (i >= n) {
      std::int64_t s = 0, e = static_cast<std::int64_t>(1) << 31;
      while (s < e) {
        std::int64_t m = s + (e - s) / 2;
        if (m * (m + 1) / 2 + m < i - n) {
          s = m + 1;
        } else {
          e = m;
        }
      }
      i = s + s - i + n + s * (s + 1) / 2;
    }
    std::print("{}", seed[i]);
  }
  std::println();
}

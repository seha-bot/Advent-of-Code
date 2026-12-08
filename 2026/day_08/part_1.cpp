import std;

int main() {
  std::cin.ignore(6); // "Seed: "
  std::string seed;
  std::cin >> seed;
  std::cin.ignore(17); // "\nPassword start: "
  int start;
  std::cin >> start;
  std::cin.ignore(18); // "\nPassword length: "
  int length;
  std::cin >> length;

  std::println("{} {} {}", seed, start, length);

  for (int n = 1; seed.size() < (start - 1) + length; ++n) {
    auto r = seed.substr(n - 1, n);
    std::ranges::reverse(r);
    seed += r;
  }

  std::println("{}", seed.substr(start - 1, length));
}

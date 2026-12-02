import std;

int main() {
  auto id = [](char c) {
    switch (c) {
    case 'r':
      return 0;
    case 'o':
      return 1;
    case 'y':
      return 2;
    case 'g':
      return 3;
    case 'b':
      return 4;
    case 'v':
      return 5;
    }
  };

  std::unordered_map<char, int> freqs;
  while (true) {
    char c;
    std::cin >> c;
    if (not std::cin) {
      break;
    }
    freqs[c] += 1;
  }

  int prev = 0, steps = 0;
  for (char c : {'r', 'v', 'b', 'g', 'y', 'o'}) {
    if (freqs[c] != 0) {
      steps += (freqs[c] - 1) * 6;
      steps += (id(c) - prev + 5) % 6 + 1;
      prev = id(c);
    }
  }
  std::println("{}", steps);
}

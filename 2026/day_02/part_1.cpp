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

  int prev = 0, steps = 0;
  while (true) {
    char c;
    std::cin >> c;
    if (not std::cin) {
      break;
    }
    steps += (id(c) - prev + 5) % 6 + 1;
    prev = id(c);
  }
  std::println("{}", steps);
}

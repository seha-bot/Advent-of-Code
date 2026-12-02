import std;

int main() {
  std::vector<int> freqs(1000);
  while (true) {
    int x;
    std::cin >> x;
    if (not std::cin) {
      break;
    }
    freqs[x] += 1;
  }

  std::size_t top[] = {0, 1, 2};
  for (std::size_t i = 0; i < freqs.size(); ++i) {
    std::ranges::sort(top, {}, [&](auto j) { return freqs[j]; });
    if (freqs[i] > freqs[top[0]]) {
      top[0] = i;
    }
  }

  std::println("{}", top[0] * top[1] * top[2]);
}

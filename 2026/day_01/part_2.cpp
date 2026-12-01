import std;

int main() {
  std::ifstream in("input.txt");
  if (!in) {
    throw std::runtime_error("Can't open input.txt");
  }

  std::vector<int> freqs(1000);
  while (true) {
    int x;
    in >> x;
    if (!in) {
      break;
    }
    freqs[x] += 1;
  }

  std::size_t top[3];
  std::size_t size = 0;
  for (std::size_t i = 0; i < freqs.size(); ++i) {
    if (freqs[i] != 0) {
      if (size < 3) {
        top[size++] = i;
        continue;
      }
      std::ranges::sort(top, {}, [&](auto j) { return freqs[j]; });
      if (freqs[i] < freqs[top[2]]) {
        top[2] = i;
      }
    }
  }

  std::println("{}", top[0] * top[1] * top[2]);
}

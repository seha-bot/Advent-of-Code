import std;

int main() {
  std::vector<std::string> mtx;
  while (true) {
    std::string row;
    std::getline(std::cin, row);
    if (not std::cin) {
      break;
    }
    mtx.push_back(std::move(row));
  }

  int cnt = 0;
  for (std::size_t i = 0; i < mtx.size(); ++i) {
    for (std::size_t j = 0; j < mtx[i].size(); ++j) {
      if (mtx[i][j] == '#') {
        for (std::size_t k = 1; k <= i and k <= j; ++k) {
          cnt += mtx[i - k][j - k] == '#' //
                 and mtx[i][j - k] == '#' //
                 and mtx[i - k][j] == '#';
        }
      }
    }
  }
  std::println("{}", cnt);
}

import std;

struct Operation {
  long long a, x, y;
  bool is_add, is_conditional, is_less;
};

struct Range {
  long long start;
  mutable long long end;
};

struct Ranges {
  void add(long long start, long long end) {
    if (not(start <= end)) {
      return;
    }

    auto it = m_data.insert(Range{start, end}).first;
    if (it == m_data.begin()) {
      ++it;
    }

    while (it != m_data.end()) {
      auto const prev = std::prev(it);
      if (not(prev->end + 1 < it->start)) {
        prev->end = std::max(it->end, prev->end);
        it = m_data.erase(it);
      } else {
        break;
      }
    }
  }

  struct Comp {
    static bool operator()(Range const &a, Range const &b) {
      return a.start < b.start;
    }
  };
  std::set<Range, Comp> m_data;
};

int main() {
  std::vector<Operation> operations;
  while (true) {
    {
      std::string s;
      std::cin >> s; // "acc"
      if (not std::cin) {
        break;
      }
    }
    Operation operation{};
    std::cin.ignore(3); // " = "
    if (std::cin.peek() == 'a') {
      std::cin.ignore(6); // "acc + ";
      std::cin >> operation.x;
      operation.is_add = true;
    } else {
      std::cin >> operation.x;
      std::cin.ignore(6); // " - acc";
      operation.is_add = false;
    }
    if (std::cin.peek() == ' ') {
      operation.is_conditional = true;
      std::cin.ignore(8); // " if acc "
      if (std::cin.peek() == '<') {
        operation.is_less = true;
      } else {
        operation.is_less = false;
      }
      std::cin.ignore(1); // "<" or ">"
      std::cin >> operation.y;
    } else {
      operation.is_conditional = false;
    }
    operations.push_back(operation);
  }

  auto apply = [](long long acc, bool is_add, long long x) {
    if (is_add) {
      return acc - x;
    } else {
      return x - acc;
    }
  };

  Ranges ranges;
  ranges.add(2026, 2026);
  for (auto operation : operations | std::views::reverse) {
    Ranges new_ranges;
    if (operation.is_conditional) {
      for (auto range : ranges.m_data) {
        auto [s, e] = range;
        auto s1 = apply(s, operation.is_add, operation.x);
        auto e1 = apply(e, operation.is_add, operation.x);
        Range range1{std::min(s1, e1), std::max(s1, e1)};

        if (operation.is_less) {
          new_ranges.add(range1.start, std::min(range1.end, operation.y - 1));
          new_ranges.add(std::max(range.start, operation.y), range.end);
        } else {
          new_ranges.add(std::max(range1.start, operation.y + 1), range1.end);
          new_ranges.add(range.start, std::min(range.end, operation.y));
        }
      }
    } else {
      for (auto range : ranges.m_data) {
        auto [s, e] = range;
        auto s1 = apply(s, operation.is_add, operation.x);
        auto e1 = apply(e, operation.is_add, operation.x);
        new_ranges.m_data.insert(Range{std::min(s1, e1), std::max(s1, e1)});
      }
    }
    ranges = std::move(new_ranges);

    // std::println("{}", ranges.m_data.size());
  }

  long long cnt = 0;
  for (auto [s, e] : ranges.m_data) {
    cnt += e - s + 1;
  }
  std::println("{}", cnt);
}

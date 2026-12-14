import std;

struct Operation {
  long long a, x, y;
  bool is_add, is_conditional, is_less;
};

struct Range {
  long long start, end;
};

struct Ranges {
  void add(long long start, long long end) {
    if (not(start <= end)) {
      return;
    }
    // std::println("DEBUG: adding [{}..{}]", start, end);
    // std::print("BEFORE: ");
    // print();

    {
      bool did_insert = false;
      for (int i = m_data.size() - 1; i >= 0; --i) {
        if (m_data[i].start <= start) {
          m_data.insert(m_data.begin() + i + 1, Range{start, end});
          did_insert = true;
          break;
        }
      }
      if (not did_insert) {
        m_data.insert(m_data.begin(), Range{start, end});
      }
    }

    // std::print("MIDDLE: ");
    // print();

    for (int i = 1; i < m_data.size(); ++i) {
      if (not(m_data[i - 1].end + 1 < m_data[i].start)) {
        m_data[i - 1].end = std::max(m_data[i].end, m_data[i - 1].end);
        m_data.erase(m_data.begin() + i);
        --i;
      }
    }

    // std::print("AFTER: ");
    // print();

    for (int i = 0; i < m_data.size(); ++i) {
      if (not(m_data[i].start <= m_data[i].end)) {
        throw "";
      }
    }
    for (int i = 1; i < m_data.size(); ++i) {
      if (not(m_data[i - 1].start < m_data[i].start)) {
        throw "";
      }
    }
    for (int i = 1; i < m_data.size(); ++i) {
      if (not(m_data[i - 1].end < m_data[i].end)) {
        throw "";
      }
    }
    for (int i = 1; i < m_data.size(); ++i) {
      if (not(m_data[i - 1].end + 1 < m_data[i].start)) {
        throw "";
      }
    }
  }

  // void print() const {
  //   for (auto [s, e] : m_data) {
  //     std::print("[{}..{}] ", s, e);
  //   }
  //   std::println();
  // }

  std::vector<Range> m_data;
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

  // ranges.add(1544, 1544);
  // ranges.add(1547, 1548);
  // ranges.add(1555, 1556);

  // ranges.add(1561, 1562);
  // return 0;

  // int fuck = operations.size();
  for (auto operation : operations | std::views::reverse) {
    Ranges new_ranges;
    // std::println("{}. OP", fuck--);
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
        new_ranges.add(std::min(s1, e1), std::max(s1, e1));
      }
    }
    ranges = std::move(new_ranges);

    std::println("{}", ranges.m_data.size());
  }

  long long cnt = 0;
  for (auto [s, e] : ranges.m_data) {
    // std::print("[{}..{}] ", s, e);
    cnt += e - s + 1;
  }
  std::println("\n{}", cnt);
}

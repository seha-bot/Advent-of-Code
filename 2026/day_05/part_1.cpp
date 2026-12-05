import std;

enum class Op { app, mul, div, rep, oct, bksp };

struct Instr {
  Op op;
  int a, b;
};

void solve(std::vector<Instr> const &instrs, std::unordered_set<int> &ys, int n,
           int x) {
  if (n == 0) {
    ys.insert(x);
    return;
  }

  for (int i = 0; i < instrs.size(); ++i) {
    switch (instrs[i].op) {
    case Op::app:
      solve(instrs, ys, n - 1, x * 10 + instrs[i].a);
      break;
    case Op::mul:
      solve(instrs, ys, n - 1, x * instrs[i].a);
      break;
    case Op::div:
      solve(instrs, ys, n - 1, x / instrs[i].a);
      break;
    case Op::rep: {
      auto str = std::to_string(x);
      for (char &c : str) {
        if (c == '0' + instrs[i].a) {
          c = '0' + instrs[i].b;
        }
      }
      solve(instrs, ys, n - 1, std::stoi(str));
      break;
    }
    case Op::oct: {
      int y = 0;
      int p10 = 1;
      int xx = x;
      while (xx != 0) {
        y += p10 * (xx % 8);
        p10 *= 10;
        xx /= 8;
      }
      solve(instrs, ys, n - 1, y);
      break;
    }
    case Op::bksp:
      solve(instrs, ys, n - 1, x / 10);
      break;
    }
  }
}

int main() {
  std::vector<Instr> instrs;

  while (true) {
    {
      char c;
      std::cin >> c; // "["
    }

    if (not std::cin) {
      break;
    }

    char const in = std::cin.peek();
    if (in == '*') {
      std::cin.ignore(); // "*"
      int a;
      std::cin >> a;
      instrs.push_back(Instr{Op::mul, a, 0});
    } else if (in == '/') {
      std::cin.ignore(); // "/"
      int a;
      std::cin >> a;
      instrs.push_back(Instr{Op::div, a, 0});
    } else if (in == 'o') {
      std::cin.ignore(3); // "oct"
      instrs.push_back(Instr{Op::oct, 0, 0});
    } else if (in == 'b') {
      std::cin.ignore(4); // "bksp"
      instrs.push_back(Instr{Op::bksp, 0, 0});
    } else {
      int a;
      std::cin >> a;
      if (std::cin.peek() == '-') {
        std::cin.ignore(2); // "->"
        int b;
        std::cin >> b;
        instrs.push_back(Instr{Op::rep, a, b});
      } else {
        instrs.push_back(Instr{Op::app, a, 0});
      }
    }
    std::cin.ignore(2); // "] "
  }

  std::unordered_set<int> ys;
  solve(instrs, ys, 3, 0);
  int sum = 0;
  for (int y : ys) {
    sum += y;
  }
  std::println("{}", sum);
}

import std;

struct V {
  V &operator-=(V v) {
    x -= v.x;
    y -= v.y;
    return *this;
  }
  V operator*(double v) const { return {x * v, y * v}; }
  V operator/(double v) const { return {x / v, y / v}; }

  double x, y;
};

using namespace std;
// taken from https://cp-algorithms.com/linear_algebra/linear-system-gauss.html
const double EPS = 1e-9;
const int INF = 2; // it doesn't actually have to be infinity or a big number

int gauss(vector<vector<double>> a, vector<double> &ans) {
  int n = (int)a.size();
  int m = (int)a[0].size() - 1;

  vector<int> where(m, -1);
  for (int col = 0, row = 0; col < m && row < n; ++col) {
    int sel = row;
    for (int i = row; i < n; ++i)
      if (abs(a[i][col]) > abs(a[sel][col]))
        sel = i;
    if (abs(a[sel][col]) < EPS)
      continue;
    for (int i = col; i <= m; ++i)
      swap(a[sel][i], a[row][i]);
    where[col] = row;

    for (int i = 0; i < n; ++i)
      if (i != row) {
        double c = a[i][col] / a[row][col];
        for (int j = col; j <= m; ++j)
          a[i][j] -= a[row][j] * c;
      }
    ++row;
  }

  ans.assign(m, 0);
  for (int i = 0; i < m; ++i)
    if (where[i] != -1)
      ans[i] = a[where[i]][m] / a[where[i]][i];
  for (int i = 0; i < n; ++i) {
    double sum = 0;
    for (int j = 0; j < m; ++j)
      sum += ans[j] * a[i][j];
    if (abs(sum - a[i][m]) > EPS)
      return 0;
  }

  for (int i = 0; i < m; ++i)
    if (where[i] == -1)
      return INF;
  return 1;
}

int main() {
  std::unordered_map<std::string, int> ids;
  auto id_of = [&ids](std::string const &s) {
    if (ids.contains(s)) {
      return ids[s];
    } else {
      int id = ids.size();
      return ids[s] = id;
    }
  };

  std::unordered_map<int, V> known;
  std::vector<std::vector<std::pair<int, double>>> lhss;
  std::vector<V> rhss;

  while (true) {
    std::string a;
    std::cin >> a;
    if (not std::cin) {
      break;
    }
    std::cin.ignore(4); // " is "
    if (std::cin.peek() == 'a') {
      std::cin.ignore(2); // "at"
      int x, y;
      std::cin >> x;
      std::cin.ignore(); // ","
      std::cin >> y;
      known[id_of(a)] = {x, y};
    } else if (std::cin.peek() == 'b') {
      std::cin.ignore(7); // "between"
      std::string b, c;
      std::cin >> b;
      std::cin.ignore(5); // " and "
      std::cin >> c;
      lhss.push_back(std::vector<std::pair<int, double>>{
          {id_of(a), 2}, {id_of(b), -1}, {id_of(c), -1}});
      rhss.push_back({});
    } else {
      int dx, dy;
      std::cin >> dx;
      std::cin.ignore(); // ","
      std::cin >> dy;
      std::cin.ignore(6); // " from "
      std::string b;
      std::cin >> b;
      lhss.push_back(
          std::vector<std::pair<int, double>>{{id_of(a), 1}, {id_of(b), -1}});
      rhss.push_back({dx, dy});
    }
    std::cin.ignore(); // "\n"
  }

  for (int i = 0; i < lhss.size(); ++i) {
    for (int j = 0; j < lhss[i].size(); ++j) {
      if (known.contains(lhss[i][j].first)) {
        rhss[i] -= known[lhss[i][j].first] * lhss[i][j].second;
        lhss[i].erase(lhss[i].begin() + j);
        --j;
      }
    }

    if (lhss[i].size() == 1) {
      known[lhss[i][0].first] = rhss[i] / lhss[i][0].second;
      lhss.erase(lhss.begin() + i);
      rhss.erase(rhss.begin() + i);
      i = -1;
    }
  }

  {
    std::queue<int> required;
    std::unordered_set<int> added;

    required.push(id_of("X"));
    while (not required.empty()) {
      auto s = required.front();
      required.pop();

      for (int i = 0; i < lhss.size(); ++i) {
        if (added.contains(i)) {
          continue;
        }

        bool should_add = false;
        for (int j = 0; j < lhss[i].size(); ++j) {
          if (lhss[i][j].first == s) {
            should_add = true;
          }
        }

        if (should_add) {
          added.insert(i);
          for (int j = 0; j < lhss[i].size(); ++j) {
            if (lhss[i][j].first != s) {
              required.push(lhss[i][j].first);
            }
          }
        }
      }
    }

    decltype(lhss) new_lhss;
    decltype(rhss) new_rhss;
    for (int i : added) {
      new_lhss.push_back(std::move(lhss[i]));
      new_rhss.push_back(rhss[i]);
    }
    lhss = std::move(new_lhss);
    rhss = std::move(new_rhss);
  }

  std::unordered_map<int, int> ids2;
  for (int i = 0; i < lhss.size(); ++i) {
    for (int j = 0; j < lhss[i].size(); ++j) {
      int s = lhss[i][j].first;
      if (not ids2.contains(s)) {
        int id = ids2.size();
        ids2[s] = id;
      }
    }
  }

  int m = lhss.size();
  int n = ids2.size();
  std::vector<std::vector<double>> mtx(m, std::vector<double>(n));
  for (int i = 0; i < lhss.size(); ++i) {
    for (int j = 0; j < lhss[i].size(); ++j) {
      mtx[i][ids2[lhss[i][j].first]] = lhss[i][j].second;
    }
  }

  for (int i = 0; i < rhss.size(); ++i) {
    mtx[i].push_back(rhss[i].x);
  }

  std::vector<double> ans;
  gauss(mtx, ans);
  std::println("{}", ans[ids2[id_of("X")]]);

  for (int i = 0; i < rhss.size(); ++i) {
    mtx[i].back() = rhss[i].y;
  }

  gauss(mtx, ans);
  std::println("{}", ans[ids2[id_of("X")]]);
}

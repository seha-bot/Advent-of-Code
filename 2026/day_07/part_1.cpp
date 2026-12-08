import std;

struct At {
  int x, y;
};

struct Between {
  std::string a, b;
};

struct From {
  int dx, dy;
  std::string a;
};

using NodeBase = std::variant<At, Between, From>;
struct Node : NodeBase {
  using NodeBase::NodeBase;
};

std::pair<int, int> location(std::unordered_map<std::string, Node> const &nodes,
                             std::string const &node_id) {
  struct Visitor {
    std::pair<int, int> operator()(At const &node) { return {node.x, node.y}; }
    std::pair<int, int> operator()(Between const &node) {
      auto [x1, y1] = location(nodes, node.a);
      auto [x2, y2] = location(nodes, node.b);
      return {x1 + (x2 - x1) / 2, y1 + (y2 - y1) / 2};
    }
    std::pair<int, int> operator()(From const &node) {
      auto [x, y] = location(nodes, node.a);
      return {x + node.dx, y + node.dy};
    }
    std::unordered_map<std::string, Node> const &nodes;
  };
  return std::visit(Visitor{nodes}, nodes.at(node_id));
}

int main() {
  std::unordered_map<std::string, Node> nodes;
  while (true) {
    std::string id;
    std::cin >> id;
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
      nodes.insert({id, At{.x = x, .y = y}});
    } else if (std::cin.peek() == 'b') {
      std::cin.ignore(7); // "between"
      std::string a, b;
      std::cin >> a;
      std::cin.ignore(5); // " and "
      std::cin >> b;
      nodes.insert({id, Between{.a = a, .b = b}});
    } else {
      int dx, dy;
      std::cin >> dx;
      std::cin.ignore(); // ","
      std::cin >> dy;
      std::cin.ignore(6); // " from "
      std::string a;
      std::cin >> a;
      nodes.insert({id, From{.dx = dx, .dy = dy, .a = a}});
    }

    std::cin.ignore(); // "\n"
  }

  std::println("{}", location(nodes, "SHOVEL"));
}

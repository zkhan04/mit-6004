#include <iostream>
#include <memory>
#include <queue>
#include <string>
#include <utility>

enum node_type { NODE_SYMBOL, NODE_SUBTREE };

struct Node;

struct Node {
  node_type type;
  float probability;
  std::string id;
  std::unique_ptr<Node> l;
  std::unique_ptr<Node> r;

  Node (node_type t, float p, std::string i, 
    std::unique_ptr<Node> left = nullptr, 
    std::unique_ptr<Node> right = nullptr)
    : type(t), probability(p), id(std::move(i)), 
    l(std::move(left)), r(std::move(right)) {}
};

// true = we wanna pop off 2nd arg
// false = pop off 1st arg
struct CompareNode {
  bool operator()(const std::unique_ptr<Node> &n1, const std::unique_ptr<Node> &n2) {
    if (n1->probability != n2->probability) {
      return n1->probability > n2->probability;
    }

    if ((n1->type == NODE_SYMBOL) && (n2->type == NODE_SYMBOL)) {
      return n1->id > n2->id;
    }

    if (n1->type == NODE_SYMBOL) {
      return false;
    }

    return true;
  };
};

std::string display_tree(const Node& n, std::string prefix = "") {

  if (n.type == NODE_SYMBOL) {
    return std::format("{} {}\n", prefix, n.id);
  } else {
    return display_tree(*n.l, prefix+"0") + display_tree(*n.r, prefix+"1");
  }
}

std::unique_ptr<Node> build_subtree(std::unique_ptr<Node> n1, std::unique_ptr<Node> n2) {
  return std::make_unique<Node>(
    NODE_SUBTREE, 
    n1->probability + n2->probability, 
    "", 
    std::move(n1), 
    std::move(n2));
}

template<typename T, typename Container, typename Compare>
T pop_top(std::priority_queue<T, Container, Compare>& pq) {
  T value = std::move(const_cast<T&>(pq.top()));
  pq.pop();
  return value;
}

int main() {
  std::priority_queue<std::unique_ptr<Node>, std::vector<std::unique_ptr<Node>>, CompareNode> pending_nodes;

  int n;
  std::cin >> n;
  for (int i = 0; i < n; i++) {
    std::string id;
    float probability;

    std::cin >> id >> probability;

    auto n = std::make_unique<Node>(NODE_SYMBOL, probability, id, nullptr, nullptr);

    pending_nodes.push(std::move(n));
  }

  while (pending_nodes.size() > 1) {
    auto n1 = pop_top(pending_nodes);
    auto n2 = pop_top(pending_nodes);

    auto parent = build_subtree(std::move(n1), std::move(n2));
    pending_nodes.push(std::move(parent));
  }

  if (!pending_nodes.empty()) {
    std::cout << display_tree(*pending_nodes.top());
  }
}

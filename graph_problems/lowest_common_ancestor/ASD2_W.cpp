#include <bits/stdc++.h>
#include <cassert>

using namespace std;

template <typename Val = int> struct SegmentTree {
  const int base;
  vector<Val> data;

  SegmentTree(const vector<Val> &values)
      : base(1 << (__lg(values.size() - 1) + 1)), data(2 * base) {
    copy(values.begin(), values.end(), data.begin() + base);

    for (int i = base - 1; i > 0; i--) {
      data[i] = data[2 * i] + data[2 * i + 1];
    }
  }

  SegmentTree(int table_size)
      : base(1 << (__lg(table_size - 1) + 1)), data(2 * base) {

    for (int i = base - 1; i > 0; i--) {
      data[i] = data[2 * i] + data[2 * i + 1];
    }
  }

  Val query(int left, int right) const {
    left += base;
    right += base;

    if (right < left) {
      return {};
    }

    if (left == right) {
      return data[left];
    }

    Val left_val = data[left];
    Val right_val = data[right];

    while (left / 2 != right / 2) {
      if (left % 2 == 0) {
        left_val = left_val + data[left + 1];
      }

      if (right % 2 == 1) {
        right_val = data[right - 1] + right_val;
      }

      left /= 2;
      right /= 2;
    }

    return left_val + right_val;
  }

  void update(int l, const function<void(Val &)> &mod) {
    l += base;
    mod(data[l]);

    while (l /= 2) {
      data[l] = data[2 * l] + data[2 * l + 1];
    }
  }
};

typedef vector<vector<int>> graph_t;

constexpr int root = 1;

struct LcaNode {
  int id, depth;

  LcaNode(int id = -1, int depth = INT_MAX) : id(id), depth(depth) {};
};

LcaNode operator+(const LcaNode &a, const LcaNode &b) {
  if (a.depth < b.depth) {
    return a;
  }
  return b;
}

vector<LcaNode> get_eulerian_tour(const graph_t &graph, vector<int> &first_occ,
                                  int start = root) {
  vector<bool> visited(graph.size(), false);
  vector<LcaNode> answer;

  assert(graph.size() == first_occ.size());

  function<void(int, int)> dfs = [&](int v, int act_depth) {
    if (visited[v]) {
      return;
    }
    visited[v] = true;

    first_occ[v] = answer.size();
    answer.emplace_back(v, act_depth);

    for (auto neig : graph[v]) {
      if (!visited[neig]) {
        dfs(neig, act_depth + 1);
        answer.emplace_back(v, act_depth);
      }
    }
  };

  dfs(start, 1);
  return answer;
}

vector<int> get_pre_postorder(const graph_t &graph, vector<int> &first_occ,
                              vector<int> &last_occ, int start) {
  vector<bool> visited(graph.size(), false);
  vector<int> answer;

  assert(first_occ.size() == last_occ.size() &&
         graph.size() == first_occ.size());

  answer.emplace_back(-1);
  function<void(int)> dfs = [&](int v) {
    if (visited[v]) {
      return;
    }
    visited[v] = true;

    first_occ[v] = answer.size();
    answer.emplace_back(v);

    for (auto neig : graph[v]) {
      if (!visited[neig]) {
        dfs(neig);
      }
    }

    last_occ[v] = answer.size();
    answer.emplace_back(v);
  };
  dfs(root);

  return answer;
}

int z;
int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;

  while (z--) {
    int n;
    cin >> n;

    graph_t graph(n + 1);

    for (int i = 0; i < n - 1; i++) {
      int a, b;
      cin >> a >> b;
      graph[a].push_back(b);
      graph[b].push_back(a);
    }

    vector<int> first_pre_post(n + 1), last_pre_post(n + 1);
    vector<int> first_eul(n + 1);

    auto pre_postorder =
        get_pre_postorder(graph, first_pre_post, last_pre_post, root);
    SegmentTree closed_tree(pre_postorder.size());

    auto eul_tour = get_eulerian_tour(graph, first_eul);
    SegmentTree<LcaNode> lca_tree(eul_tour);

    int q;
    cin >> q;
    while (q--) {
      char query;
      cin >> query;

      int number, second_number;
      switch (query) {
      case '-':
        cin >> number;
        closed_tree.update(first_pre_post[number], [](auto &val) { val++; });
        closed_tree.update(last_pre_post[number], [](auto &val) { val--; });
        break;

      case '+':
        cin >> number;
        closed_tree.update(first_pre_post[number], [](auto &val) { val--; });
        closed_tree.update(last_pre_post[number], [](auto &val) { val++; });
        break;

      case '?':
        cin >> number >> second_number;
        if (first_eul[number] > first_eul[second_number]) {
          swap(number, second_number);
        }

        auto lca =
            lca_tree.query(first_eul[number], first_eul[second_number]).id;

        auto answer = closed_tree.query(0, first_pre_post[number]) +
                      closed_tree.query(0, first_pre_post[second_number]) -
                      2 * closed_tree.query(0, first_pre_post[lca] - 1);

        cout << (answer == 0 ? "TAK" : "NIE") << '\n';
        break;
      }
    }
  }

  return 0;
}

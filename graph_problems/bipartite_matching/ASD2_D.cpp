#include <cstddef>
#include <iostream>
#include <vector>

using namespace std;

typedef vector<vector<int>> graph_t;

constexpr int not_matched = -1;

bool augment(const graph_t &graph, vector<bool> &visited, vector<int> &matching,
             int vertex) {
  if (visited[vertex]) {
    return false;
  }
  visited[vertex] = true;
  for (auto neig : graph[vertex]) {
    if (matching[neig] == not_matched ||
        augment(graph, visited, matching, matching[neig])) {
      matching[vertex] = neig;
      matching[neig] = vertex;
      return true;
    }
  }

  return false;
}

vector<int> turbo_matching(const graph_t &graph) {
  bool augmented = true;
  vector<int> matching(graph.size(), not_matched);

  while (augmented) {
    augmented = false;
    vector<bool> visited(graph.size(), false);

    for (size_t vertex = 0; vertex < graph.size(); vertex++) {
      if (matching[vertex] == not_matched &&
          augment(graph, visited, matching, vertex)) {
        augmented = true;
      }
    }
  }

  return matching;
}

int main(int argc, char *argv[]) {
  int z;

  cin >> z;

  while (z--) {
    int n, m;

    cin >> n >> m;

    graph_t graph(2 * (n + 1));

    for (int i = 0; i < m; i++) {
      int a, b;

      cin >> a >> b;

      graph[a].push_back(b + n);
      graph[b + n].push_back(a);
    }

    auto matching = turbo_matching(graph);

    int answer = 0;
    for (size_t i = 0; i < graph.size(); i++) {
      answer += (matching[i] != not_matched);
    }

    /*cerr << answer << '\n';*/
    cout << ((answer == 2 * n) ? "TAK" : "NIE") << '\n';
  }

  return 0;
}

#include <algorithm>
#include <bits/stdc++.h>
#include <climits>
#include <vector>

using namespace std;

int z;

struct Edge {
  int from, to, capacity, flow;
};

typedef vector<vector<int>> graph_type;
typedef vector<Edge> edge_list;

#define UNSET -1

void global_relabel(graph_type &reversed_graph, edge_list &edges, int source,
                    int sink) {}

void push(vector<int> &overflow, edge_list &edges,
          vector<vector<int>> &height_buckets, int edge_id) {
  Edge &e = edges[edge_id];
  int flow = min(e.capacity - e.flow, overflow[e.from]);

  Edge &rev_e = edges[edge_id ^ 1];

  e.flow += flow;
  rev_e.flow -= flow;

  overflow[e.from] -= flow;
  overflow[e.to] += flow;

  if (flow && overflow[e.to] == flow) {
    /*TODO: mark e.to as active */
  }
}

void relabel(vector<int> &height, graph_type &graph, edge_list &edges,
             int vertex) {
  int min_height = INT_MAX;
  for (auto edge_id : graph[vertex]) {
    Edge &e = edges[edge_id];

    if (e.flow < e.capacity) {
      min_height = min(min_height, height[e.to] + 1);
    }
  }

  if (min_height != INT_MAX) {
    height[vertex] = min_height;
  }
}

void discharge(graph_type &graph, edge_list &edges, vector<int> &to_evaluate,
               vector<int> &height, vector<int> &overflow,
               vector<vector<int>> &height_buckets, int vertex) {
  while (overflow[vertex] > 0) {
    while (to_evaluate[vertex] < graph[vertex].size()) {
      int edge_id = graph[vertex][to_evaluate[vertex]];
      to_evaluate[vertex]++;

      Edge &e = edges[edge_id];

      if (e.capacity > e.flow && height[vertex] == height[e.to] + 1) {
        push(overflow, edges, height_buckets, edge_id);
      }
    }

    relabel(height, graph, edges, vertex);
    to_evaluate[vertex] = 0;
  }
}

int max_flow(graph_type &graph, edge_list &edges, int source, int sink,
             int vertices_count, int edges_count) {
  /*init height*/
  vector<int> height(vertices_count + 1, 0);
  height[source] = vertices_count;

  /*init overflow*/
  vector<int> overflow(vertices_count + 1, 0);
  overflow[source] = INT_MAX;

  /*init reversed graph*/
  graph_type reversed_graph;
  for (int i = 0; i < graph.size(); i++) {
    for (int edge_id : graph[i]) {
      reversed_graph[edges[edge_id].to].push_back(edge_id);
    }
  }

  /*init height buckets*/
  vector<vector<int>> height_buckets(2 * vertices_count + 1);
  int active_count = 0;

  /*fill source neighbours with water*/
  for (auto edge_to_neig_id : graph[source]) {
    push(overflow, edges, height_buckets, edge_to_neig_id);
  }

  vector<int> to_evaluate(vertices_count + 1, 0);

  /*while there are active vertices*/
  while (active_count) {
    for (size_t i = height_buckets.size() - 1; i >= 0; i--) {
      if (!height_buckets[i].empty()) {
        discharge(graph, edges, to_evaluate, height, overflow, height_buckets,
                  height_buckets[i].back());

        active_count--;
        break;
      }
    }
  }

  return overflow[sink];
}

int main(int argc, char *argv[]) {
  cin >> z;
  while (z--) {
    int n, m, s, t;

    cin >> n >> m >> s >> t;
    graph_type graph(n + 1);
    edge_list edges;

    for (int i = 0; i < m; i++) {
      int from, to, capacity;

      cin >> from >> to >> capacity;
      graph[from].push_back(edges.size());
      edges.push_back({from, to, capacity, 0});

      graph[to].push_back(edges.size());
      edges.push_back({to, from, 0, 0});
    }

    cout << max_flow(graph, edges, s, t, n, m) << '\n';
  }

  return 0;
}

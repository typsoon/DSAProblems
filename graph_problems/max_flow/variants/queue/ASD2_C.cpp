#include <algorithm>
#include <bits/stdc++.h>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <ios>
#include <queue>
#include <vector>

using namespace std;

#define int long long

int z;

/*@brief used for example for indices*/
typedef uint32_t small_int;

struct Edge {
  small_int from, to;
  int capacity, flow;
};

typedef vector<vector<small_int>> graph_type;
typedef vector<Edge> edge_list;

#define UNSET -1

void bfs(graph_type &reversed_graph, edge_list &edges,
         vector<small_int> &height, small_int start, small_int initial_value) {
  queue<small_int> to_evaluate;
  to_evaluate.push(start);
  height[start] = initial_value;

  while (!to_evaluate.empty()) {
    int v = to_evaluate.front();
    to_evaluate.pop();

    for (auto edge_id : reversed_graph[v]) {
      Edge &e = edges[edge_id];

      if (height[e.to] != UNSET || e.flow == e.capacity) {
        continue;
      }

      height[e.to] = height[e.from] + 1;
      to_evaluate.push(e.to);
    }
  }
}

void global_relabel(graph_type &reversed_graph, edge_list &edges,
                    vector<small_int> &height, small_int source,
                    small_int sink) {
  height.assign(height.size(), UNSET);
  height[sink] = 0;
  height[source] = reversed_graph.size() - 1;

  bfs(reversed_graph, edges, height, sink, 0);
  bfs(reversed_graph, edges, height, source, reversed_graph.size() - 1);
}

void push(vector<int> &overflow, edge_list &edges,
          queue<small_int> &active_vertices, small_int edge_id) {
  Edge &e = edges[edge_id];
  int flow = min(e.capacity - e.flow, overflow[e.from]);

  Edge &rev_e = edges[edge_id ^ 1];

  e.flow += flow;
  rev_e.flow -= flow;

  overflow[e.to] += flow;
  overflow[e.from] -= flow;

  if (flow && overflow[e.to] == flow) {
    active_vertices.push(e.to);
  }
}

void relabel(vector<small_int> &height, graph_type &graph, edge_list &edges,
             small_int vertex) {
  small_int min_height = INT_MAX;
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

void discharge(graph_type &graph, edge_list &edges,
               vector<small_int> &to_evaluate, vector<small_int> &height,
               vector<int> &overflow, queue<small_int> &active_vertices,
               small_int vertex) {
  auto &next_to_eval = to_evaluate;
  auto &neig_list = graph[vertex];
  while (overflow[vertex] > 0) {
    if (next_to_eval[vertex] < neig_list.size()) {
      auto edge_id = neig_list[next_to_eval[vertex]];
      Edge &e = edges[edge_id];

      if (e.capacity > e.flow && height[vertex] == height[e.to] + 1) {
        push(overflow, edges, active_vertices, edge_id);
      } else {
        next_to_eval[vertex]++;
      }
    } else {
      relabel(height, graph, edges, vertex);
      next_to_eval[vertex] = 0;
    }
  }
}

int max_flow(graph_type &graph, edge_list &edges, int source, int sink,
             int vertices_count, int edges_count) {
  /*init height*/
  vector<small_int> height(graph.size(), 0);
  height[source] = vertices_count;

  /*init overflow*/
  vector<int> overflow(graph.size(), 0);
  overflow[source] = INT_MAX;

  /*init reversed graph*/
  graph_type reversed_graph(graph.size());
  for (size_t i = 0; i < graph.size(); i++) {
    for (int edge_id : graph[i]) {
      reversed_graph[edges[edge_id].to].push_back(edge_id);
    }
  }

  /*init height buckets*/
  queue<small_int> active_vertices;

  /*fill source neighbours with water*/
  for (auto edge_to_neig_id : graph[source]) {
    push(overflow, edges, active_vertices, edge_to_neig_id);
  }

  vector<small_int> to_evaluate(graph.size(), 0);

  /*init global relabel counter*/
  small_int global_relabel_counter = 0;

  /*while there are active vertices*/
  while (!active_vertices.empty()) {
    small_int vertex = active_vertices.front();
    active_vertices.pop();

    if (vertex != source && vertex != sink) {
      discharge(graph, edges, to_evaluate, height, overflow, active_vertices,
                vertex);

      if (global_relabel_counter ==
          max(vertices_count + edges_count, (int)1000)) {
        /*global_relabel(graph, edges, height, source, sink);*/
        global_relabel_counter = 0;
      }
      global_relabel_counter++;
    }
  }

  return overflow[sink];
}

int32_t main(int32_t argc, char *argv[]) {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);

  cin >> z;
  while (z--) {
    int n, m, s, t;

    cin >> n >> m >> s >> t;
    graph_type graph(n + 1);
    edge_list edges;

    for (int i = 0; i < m; i++) {
      small_int from, to;
      int capacity;

      cin >> from >> to >> capacity;
      graph[from].push_back(edges.size());
      edges.push_back({from, to, capacity, 0});

      graph[to].push_back(edges.size());
      edges.push_back({to, from, capacity, capacity});
    }

    cout << max_flow(graph, edges, s, t, n, m) << '\n';
  }

  return 0;
}

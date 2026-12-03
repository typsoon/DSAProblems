#include <bits/stdc++.h>
#include <limits>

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

#define UNSET INT_MAX

vector<small_int> height;
graph_type reversed_graph;
edge_list edges;

void bfs(small_int start, small_int initial_value) {
  queue<small_int> bfs_to_evaluate;
  bfs_to_evaluate.push(start);
  height[start] = initial_value;

  while (!bfs_to_evaluate.empty()) {
    auto v = bfs_to_evaluate.front();
    bfs_to_evaluate.pop();

    for (auto edge_id : reversed_graph[v]) {
      Edge &e = edges[edge_id];

      if (height[e.from] != UNSET || e.flow == e.capacity) {
        continue;
      }

      height[e.from] = height[e.to] + 1;
      bfs_to_evaluate.push(e.from);
    }
  }
}

void global_relabel(small_int source, small_int sink) {
  height.assign(height.size(), UNSET);
  height[sink] = 0;
  height[source] = reversed_graph.size() - 1;

  bfs(sink, 0);
  bfs(source, reversed_graph.size() - 1);
}

vector<int> overflow;
queue<small_int> active_vertices;

void push(small_int edge_id) {
  Edge &e = edges[edge_id];
  auto flow = min(e.capacity - e.flow, overflow[e.from]);

  Edge &rev_e = edges[edge_id ^ 1];

  e.flow += flow;
  rev_e.flow -= flow;

  overflow[e.to] += flow;
  overflow[e.from] -= flow;

  if (flow && overflow[e.to] == flow) {
    active_vertices.push(e.to);
  }
}

graph_type graph;

void relabel(small_int vertex) {
  small_int min_height = INT_MAX;
  for (auto edge_id : graph[vertex]) {
    Edge &e = edges[edge_id];

    if (e.flow < e.capacity) {
      min_height = min(min_height, height[e.to]);
    }
  }

  if (min_height != INT_MAX) {
    height[vertex] = min_height + 1;
  }
}

vector<small_int> next_to_eval;

void discharge(small_int vertex) {
  auto &neig_list = graph[vertex];
  while (overflow[vertex] > 0) {
    if (next_to_eval[vertex] < neig_list.size()) {
      auto edge_id = neig_list[next_to_eval[vertex]];
      Edge &e = edges[edge_id];

      if (e.flow < e.capacity && height[vertex] == height[e.to] + 1) {
        push(edge_id);
      } else {
        next_to_eval[vertex]++;
      }
    } else {
      relabel(vertex);
      next_to_eval[vertex] = 0;
    }
  }
}

int max_flow(graph_type &graph_local, edge_list &edges_local, small_int source,
             small_int sink, small_int vertices_count, small_int edges_count) {
  graph = graph_local;
  edges = edges_local;

  /*init height*/
  height = vector<small_int>(graph.size(), 0);
  height[source] = vertices_count;

  /*init overflow*/
  overflow = vector<int>(graph.size(), 0);
  overflow[source] = numeric_limits<int>::max();

  /*init reversed graph*/
  reversed_graph = graph_type(graph.size());
  for (size_t i = 0; i < graph.size(); i++) {
    for (int edge_id : graph[i]) {
      reversed_graph[edges[edge_id].to].push_back(edge_id);
    }
  }

  /*init height buckets*/
  active_vertices = queue<small_int>();

  /*fill source neighbours with water*/
  for (auto edge_to_neig_id : graph[source]) {
    push(edge_to_neig_id);
  }

  next_to_eval = vector<small_int>(graph.size(), 0);

  /*init global relabel counter*/
  small_int global_relabel_counter = 0;

  /*while there are active vertices*/
  while (!active_vertices.empty()) {
    small_int vertex = active_vertices.front();
    active_vertices.pop();

    if (vertex != source && vertex != sink) {
      discharge(vertex);

      if (global_relabel_counter ==
          max(vertices_count + edges_count, (small_int)100)) {
        /*max(vertices_count + edges_count, (small_int)1000)) {*/
        global_relabel(source, sink);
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

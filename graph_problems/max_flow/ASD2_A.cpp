#include <algorithm>
#include <bits/stdc++.h>
#include <cstdio>
#include <iostream>

using namespace std;

int z;

struct Edge {
  int from, to, capacity;
};

#define flow_type vector<Edge>
#define graph vector<vector<int>>

#define I_AM_SINK -2
#define UNVISITED -1

pair<int, vector<int>> bfs(int source, int sink, flow_type &edge_list,
                           graph &edges_out) {
  vector<int> parent_ed_id(edges_out.size(), UNVISITED);
  parent_ed_id[source] = I_AM_SINK;
  queue<pair<int, int>> to_evaluate;
  to_evaluate.push({source, INT_MAX});

  while (!to_evaluate.empty()) {
    auto [vertex, max_flow] = to_evaluate.front();
    to_evaluate.pop();

    for (auto edge_id : edges_out[vertex]) {
      auto [_, to, capacity] = edge_list[edge_id];
      if (parent_ed_id[to] != UNVISITED || capacity <= 0) {
        continue;
      }

      /*cerr << vertex << ' ' << to << ' ' << edge_id << " flow "*/
      /*     << edge_list[edge_id].capacity << " from, to "*/
      /*     << edge_list[edge_id].from << ' ' << edge_list[edge_id].to <<
       * '\n';*/

      parent_ed_id[to] = edge_id;
      int new_max_flow = min(capacity, max_flow);

      if (to == sink) {
        return {new_max_flow, parent_ed_id};
      }

      to_evaluate.push({to, new_max_flow});
    }
  }

  return {0, parent_ed_id};
}

int ford_fulkerson(int source, int sink, const flow_type &edge_list,
                   graph &edges_out) {
  flow_type residual = edge_list;
  int max_flow = 0;

  while (true) {
    auto [max_flow_val, parent_ed_id] = bfs(source, sink, residual, edges_out);
    if (!max_flow_val) {
      return max_flow;
    }

    max_flow += max_flow_val;
    int act_v = sink;

    while (act_v != source) {
      /*cerr << "still OK " << act_v << ' ' << max_flow_val << '\n';*/
      int prev_ed_id = parent_ed_id[act_v];

      residual[prev_ed_id].capacity -= max_flow_val;
      residual[prev_ed_id ^ 1].capacity += max_flow_val;
      act_v = residual[prev_ed_id].from;
    }
  }

  return max_flow;
}

int main(int argc, char *argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  cin >> z;

  while (z--) {
    int n, m;

    cin >> n >> m;

    int separator = n;
    int source = 0;
    int sink = n + m + 1;

    graph edges_out(sink + 1);
    flow_type edge_list;

    for (int i = 1; i <= n; i++) {
      int prod_val;
      std::cin >> prod_val;

      edges_out[source].push_back(edge_list.size());
      edge_list.push_back({source, i, prod_val});

      edges_out[i].push_back(edge_list.size());
      edge_list.push_back({i, source, 0});
    }

    for (int i = 1; i <= m; i++) {
      int demand;
      std::cin >> demand;

      int v_num = separator + i;

      edges_out[v_num].push_back(edge_list.size());
      edge_list.push_back({v_num, sink, demand});

      edges_out[sink].push_back(edge_list.size());
      edge_list.push_back({sink, v_num, 0});
    }

    for (int i = 1; i <= n; i++) {
      for (int j = 1; j <= m; j++) {
        int temp;
        cin >> temp;

        int v_num = n + j;

        edges_out[i].push_back(edge_list.size());
        edge_list.push_back({i, v_num, temp ? INT_MAX : 0});

        edges_out[v_num].push_back(edge_list.size());
        edge_list.push_back({v_num, i, 0});
      }
    }

    std::cout << ford_fulkerson(source, sink, edge_list, edges_out) << '\n';
  }

  return 0;
}

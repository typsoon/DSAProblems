#include <bits/stdc++.h>

using namespace std;

int z;

struct Edge {
  int from, to, capacity;
};

typedef vector<Edge> edge_list;
typedef vector<vector<int>> graph_type;

struct graph_manager {
  edge_list ed_list;
  graph_type edges_out;

  void add_edge(Edge e) {
    edges_out[e.from].push_back(ed_list.size());
    ed_list.push_back(e);

    edges_out[e.to].push_back(ed_list.size());
    ed_list.push_back({e.to, e.from, 0});
  }

  graph_manager(int size) : edges_out(size) {}
};

struct index_getter {
  const int num_cols;

  int operator()(int row, int col) { return row * num_cols + col; }
  pair<int, int> row_col(int idx) const {
    return {idx / num_cols, idx % num_cols};
  };
  index_getter(int num_cols) : num_cols(num_cols) {}
};

typedef vector<string> board_type;

#define I_AM_SOURCE -2
#define NOT_SET -1
pair<int, vector<int>> bfs(int source, int sink, const edge_list &max_flow,
                           const graph_type &edges_out) {
  vector<int> prev_bfs_edge(edges_out.size(), NOT_SET);
  queue<pair<int, int>> to_evaluate;
  to_evaluate.push({source, INT_MAX});
  prev_bfs_edge[source] = I_AM_SOURCE;

  while (!to_evaluate.empty()) {
    auto [vertex, flow] = to_evaluate.front();
    to_evaluate.pop();

    for (int edge_id : edges_out[vertex]) {
      auto [_, to, capacity] = max_flow[edge_id];

      if (capacity <= 0 || prev_bfs_edge[to] != NOT_SET) {
        continue;
      }

      prev_bfs_edge[to] = edge_id;
      flow = min(flow, capacity);
      if (to == sink) {
        return {flow, prev_bfs_edge};
      }

      to_evaluate.push({to, flow});
    }
  }

  return {0, prev_bfs_edge};
}

pair<int, board_type> ford_fulkerson(const int source, const int sink,
                                     const graph_manager &gr_man,
                                     const index_getter &index,
                                     const board_type &board, int max_row,
                                     int max_col) {
  board_type answer = board;
  edge_list residual = gr_man.ed_list;
  int max_flow_val = 0;

  vector<int> last_bfs_last_edge;
  while (true) {
    auto [flow, bfs_last_edge] = bfs(source, sink, residual, gr_man.edges_out);
    /*cerr << flow << '\n';*/
    if (flow <= 0) {
      last_bfs_last_edge = bfs_last_edge;
      break;
    }

    int act = sink;
    max_flow_val += flow;

    while (act != source) {
      int edge_id = bfs_last_edge[act];
      /*cerr << act << ' ';*/

      residual[edge_id].capacity -= flow;
      residual[edge_id ^ 1].capacity += flow;
      act = residual[edge_id].from;
    }
    /*cerr << '\n';*/
  }

  for (size_t i = 0; i < gr_man.edges_out.size(); i++) {
    if (last_bfs_last_edge[i] == NOT_SET) {
      continue;
    }

    auto [row, col] = index.row_col(i);

    if (row > max_row || col > max_col) {
      continue;
    }

    if (answer[row][col] == 'x') {
      continue;
    }

    /*cerr << row << ' ' << col << '\n';*/
    answer[row][col] = '#';
  }

  return {max_flow_val, answer};
}

int main(int argc, char *argv[]) {
  /*ios_base::sync_with_stdio(false);*/
  cin >> z;

  while (z--) {
    int n_rows, m_cols;

    cin >> n_rows >> m_cols;

    int board_size = (n_rows + 2) * (m_cols + 2);
    int vertices_num = 3 * board_size + 3;
    int source = vertices_num - 2;
    int sink = vertices_num - 1;

    graph_manager gr_man(vertices_num);
    index_getter index(m_cols + 2);

    vector<string> board(n_rows + 2, string(m_cols + 2, 'x'));

    /*Input board*/
    getchar();
    for (int row = 1; row <= n_rows; row++) {
      for (int col = 1; col <= m_cols; col++) {
        board[row][col] = getchar();
      }
      getchar();
    }

    /*Construct graph*/
    for (int row = 0; row < n_rows + 2; row++) {
      for (int col = 0; col < m_cols + 2; col++) {
        char symbol = board[row][col];
        int our_index = index(row, col);
        if (symbol == 'x') {
          gr_man.add_edge({our_index, sink, INT_MAX});
        } else if (symbol == '#') {
          gr_man.add_edge({source, our_index, INT_MAX});
        }

        if (!row || !col) {
          continue;
        }

        /*x is 1 if our neig is one step down and 2 if it is one step left*/
        for (auto [row_neig, col_neig, x] :
             {make_tuple(row - 1, col, 1), make_tuple(row, col - 1, 2)}) {
          char neig_symbol = board[row_neig][col_neig];
          int neig_index = index(row_neig, col_neig);

          if (symbol == 'x') {
            if (neig_symbol != 'x') {
              gr_man.add_edge({neig_index, our_index, 1});
            }
          } else {
            gr_man.add_edge({our_index, neig_index, 1});
            if (neig_symbol != 'x') {
              gr_man.add_edge({neig_index, our_index + x * board_size, 1});
              gr_man.add_edge({our_index + x * board_size, our_index, 1});
            }
          }
        }
      }
    }

    /*Ford fulkerson*/
    /*ford_fulkerson(source, sink, gr_man, index, board, n_rows, m_cols);*/

    auto [max_flow_val, answer] =
        ford_fulkerson(source, sink, gr_man, index, board, n_rows, m_cols);
    /*pair<int, board_type> ans =*/
    /*    ford_fulkerson(source, sink, gr_man, index, board, n_rows, m_cols);*/
    /**/
    /*int max_flow_val = ans.first;*/
    /*board_type answer = ans.second;*/
    /*vector<string> answer =*/
    /*    ford_fulkerson(source, sink, gr_man, index, board, n_rows, m_cols)*/
    /*        .second;*/

    /*Print answer*/
    cout << max_flow_val << '\n';
    for (int row = 1; row <= n_rows; row++) {
      cout << answer[row].substr(1, m_cols) << '\n';
    }
  }

  return 0;
}

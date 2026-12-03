#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
#include <iostream>
#include <list>
#include <utility>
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

void update_vertex_cover(const graph_t &graph, const vector<int> &matching,
                         vector<bool> &visited, list<int> &cover, int vertex) {
  if (visited[vertex]) {
    return;
  }
  visited[vertex] = true;

  for (auto neigb : graph[vertex]) {
    if (!visited[neigb] && matching[neigb] != not_matched) {
      visited[neigb] = true;
      cover.emplace_back(neigb);
      update_vertex_cover(graph, matching, visited, cover, matching[neigb]);
    }
  }
}

struct index_util {
  int cols_num;
  int operator()(int row, int col) { return row * cols_num + col; }
  pair<int, int> row_col(int val) { return {val / cols_num, val % cols_num}; }
};

bool is_in_left_part(int vertex, index_util &index) {
  auto [row, col] = index.row_col(vertex);
  return col % 2;
}

list<int> vertex_cover(const graph_t &graph, const vector<int> &matching,
                       index_util &index) {
  list<int> cover;
  vector<bool> visited(graph.size(), false);

  for (size_t i = 0; i < graph.size(); i++) {
    if (matching[i] == not_matched) {
      update_vertex_cover(graph, matching, visited, cover, i);
    }
  }

  for (size_t i = 0; i < graph.size(); i++) {
    // if (!visited[i] && !is_in_left_part(i, index)) {
    //   cover.emplace_back(i);
    // }

    update_vertex_cover(graph, matching, visited, cover, i);
  }

  return cover;
}

int main(int argc, char *argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int z;

  cin >> z;

  while (z--) {
    int n_rows, m_cols;

    cin >> n_rows >> m_cols;

    graph_t graph(n_rows * m_cols);
    index_util index{m_cols};

    vector<string> board(n_rows);

    for (int i = 0; i < n_rows; i++) {
      cin >> board[i];
    }

    for (int row = 0; row < n_rows; row++) {
      for (int col = 0; col < m_cols; col++) {
        if (board[row][col] == 'x') {
          continue;
        }

        for (auto [row_neigb, col_neigb] :
             vector<pair<int, int>>{{row, col - 1},
                                    {row - 1, col - 1},
                                    {row - 1, col + 1},
                                    {row, col + 1}}) {
          if (row_neigb < 0 || col_neigb < 0 || col_neigb >= m_cols ||
              board[row_neigb][col_neigb] == 'x') {
            continue;
          }

          int my_index = index(row, col);
          int neig_index = index(row_neigb, col_neigb);

          graph[my_index].push_back(neig_index);
          graph[neig_index].push_back(my_index);
        }
      }
    }

    auto matching = turbo_matching(graph);

    auto cover = vertex_cover(graph, matching, index);
    vector<int> is_in_cover(graph.size(), false);

    for (auto v : cover) {
      is_in_cover[v] = true;
    }
    list<int> independent_set;
    for (size_t i = 0; i < graph.size(); i++) {
      if (!is_in_cover[i]) {
        independent_set.emplace_back(i);
      }
    }

    int answer = 0;
    for (auto vertex : independent_set) {
      auto [row, col] = index.row_col(vertex);
      if (board[row][col] != 'x') {
        board[row][col] = 's';
        answer++;
      }
    }

    cout << answer << '\n';
    for (auto row : board) {
      cout << row << '\n';
    }
  }

  return 0;
}

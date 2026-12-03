#include <bits/stdc++.h>

using namespace std;

int z;

constexpr int root = 0;
constexpr int warden = 1;

#define UNSET -1

struct vertex {
  array<int, 2> go = {UNSET, UNSET};
  int fail_link = UNSET;
  bool is_accepting = false;
};

vertex warden_v{
    {root, root},
    UNSET,
    false,
};

void add_to_trie(vector<vertex> &vertices, int act_vertex, const string &str,
                 size_t pos = 0) {
  if (pos == str.size()) {
    vertices[act_vertex].is_accepting = true;
    return;
  }

  int act_char = (str.at(pos) == '0' ? 0 : 1);

  if (vertices[act_vertex].go[act_char] == UNSET) {
    vertices[act_vertex].go[act_char] = vertices.size();
    vertices.push_back(vertex());
  }

  add_to_trie(vertices, vertices[act_vertex].go[act_char], str, pos + 1);
}

void gen_fail_links(vector<vertex> &vertices) {
  vector<int> dist(vertices.size(), UNSET);
  queue<int> to_evaluate;

  dist[root] = 0;
  to_evaluate.push(root);
  vertices[root].fail_link = warden;

  while (!to_evaluate.empty()) {
    auto v = to_evaluate.front();
    auto &v_vertex = vertices[v];
    to_evaluate.pop();

    for (auto letter_to_neig : {0, 1}) {
      auto neig_v = v_vertex.go[letter_to_neig];

      if (neig_v == UNSET) {
        v_vertex.go[letter_to_neig] =
            vertices[v_vertex.fail_link].go[letter_to_neig];
      } else if (dist[neig_v] == UNSET) {
        dist[neig_v] = dist[v] + 1;
        to_evaluate.push(neig_v);

        auto &neig_vertex = vertices[neig_v];

        neig_vertex.fail_link = vertices[v_vertex.fail_link].go[letter_to_neig];

        if (vertices[neig_vertex.fail_link].is_accepting ||
            v_vertex.is_accepting) {
          neig_vertex.is_accepting = true;
        }
      }
    }
  }
}

#define SEEN 1
#define PROCESSED 2

bool has_cycle(vector<int> &vis_state, vector<vertex> &vertices, int act_v) {
  if (vis_state[act_v] != UNSET || vertices[act_v].is_accepting) {
    return false;
  }
  vis_state[act_v] = SEEN;

  for (auto neig_letter : {0, 1}) {
    auto neig_v = vertices[act_v].go[neig_letter];

    if (vis_state[neig_v] == SEEN) {
      return true;
    } else if (vis_state[neig_v] == UNSET &&
               has_cycle(vis_state, vertices, neig_v)) {
      return true;
    }
  }

  vis_state[act_v] = PROCESSED;
  return false;
}

int main(int argc, char *argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;

  while (z--) {
    int n;
    cin >> n;

    vector<string> viruses;

    while (n--) {
      string temp;
      cin >> temp;
      viruses.push_back(temp);
    }

    vector<vertex> vertices(2);
    vertices[1] = warden_v;

    for (auto &str : viruses) {
      add_to_trie(vertices, root, str);
    }
    gen_fail_links(vertices);

    vector<int> vis_state(vertices.size(), UNSET);
    cout << (has_cycle(vis_state, vertices, root) ? "TAK" : "NIE") << '\n';
  }

  return 0;
}

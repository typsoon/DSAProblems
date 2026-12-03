#include <algorithm>
#include <bits/stdc++.h>
#include <ios>
#include <tuple>
#include <vector>

using namespace std;

int z;

enum event_type { circle_start, circle_end };

struct circle {
  int x, y, r;

  int get_upper_y() const { return y + r; }
  int get_lower_y() const { return y - r; }

  pair<int, int> get_left() { return {x - r, y}; }
  pair<int, int> get_right() { return {x + r, y}; }
};

typedef tuple<int, circle, event_type, int> event;

vector<int> enclosing(const vector<event> &events) {
  set<tuple<int, event_type, int>> to_evaluate;

  vector<int> answer(events.size() / 2, 0);

  for (const auto &e : events) {
    const auto &[_, circle, e_type, id] = e;
    const auto &[x, y, r] = circle;

    if (e_type == circle_start) {
      auto nearest = to_evaluate.lower_bound({y, circle_start, -1e7});
      if (nearest != to_evaluate.end()) {
        auto [_, nearest_e_type, nearest_id] = *nearest;

        answer[id] = (nearest_e_type == circle_start) ? answer[nearest_id]
                                                      : nearest_id + 1;
      }

      to_evaluate.insert({circle.get_lower_y(), circle_start, id});
      to_evaluate.insert({circle.get_upper_y(), circle_end, id});

    } else {
      to_evaluate.erase({circle.get_lower_y(), circle_start, id});
      to_evaluate.erase({circle.get_upper_y(), circle_end, id});
    }
  }

  return answer;
}

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;

  while (z--) {
    int n;

    cin >> n;

    vector<event> events;

    for (int i = 0; i < n; i++) {
      int x, y, r;
      cin >> x >> y >> r;

      events.push_back({x - r, {x, y, r}, circle_start, i});
      events.push_back({x + r, {x, y, r}, circle_end, i});
    }

    sort(events.begin(), events.end(), [](const event &a, const event &b) {
      auto &a_circ = get<1>(a), &b_circ = get<1>(b);
      auto &a_srt_x = get<0>(a), &b_srt_x = get<0>(b);

      return make_tuple(a_srt_x, a_circ.y) < make_tuple(b_srt_x, b_circ.y);
    });

    auto encl = enclosing(events);

    for (auto el : encl) {
      cout << el << '\n';
    }
  }

  return 0;
}

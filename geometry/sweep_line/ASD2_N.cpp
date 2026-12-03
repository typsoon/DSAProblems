#include <bits/stdc++.h>

using namespace std;

int z;

enum event_type { circle_start, circle_end };

struct circle {
  int x, y, r;

  // int get_upper_y() const { return y + r; }
  // int get_lower_y() const { return y - r; }

  // pair<int, int> get_left() { return {x - r, y}; }
  // pair<int, int> get_right() { return {x + r, y}; }

  double get_y_at(double x_pt, event_type tp) const {
    double y_dbl = y, r_dbl = r, x_dbl = x;
    x_pt = abs(x_pt - x_dbl);

    double h = sqrt(r_dbl * r_dbl - x_pt * x_pt);

    return y_dbl + ((tp == circle_start) ? -h : h);
  }
};

typedef tuple<int, circle, event_type, int> event;

typedef tuple<circle, event_type, int> set_el;

struct comparator {
  static double x;
  bool operator()(const set_el &a, const set_el &b) const {
    auto &[a_circ, a_tp, a_idx] = a;
    auto &[b_circ, b_tp, b_idx] = b;

    return make_tuple(a_circ.get_y_at(x, a_tp), a_tp, a_idx) <
           make_tuple(b_circ.get_y_at(x, b_tp), b_tp, b_idx);
  }
};

double comparator::x = -20;

vector<int> enclosing(const vector<event> &events) {
  set<set_el, comparator> to_evaluate;

  vector<int> answer(events.size() / 2, 0);

  for (const auto &e : events) {
    const auto &[strt_x, circ, e_type, id] = e;

    comparator::x = strt_x;

    if (e_type == circle_start) {
      // auto nearest = to_evaluate.lower_bound({y, circle_start, -10});
      auto nearest = to_evaluate.lower_bound({circ, circle_start, -10});
      if (nearest != to_evaluate.end()) {
        auto [_, nearest_e_type, nearest_id] = *nearest;

        answer[id] = (nearest_e_type == circle_start) ? answer[nearest_id]
                                                      : nearest_id + 1;
      }

      to_evaluate.insert({circ, circle_start, id});
      to_evaluate.insert({circ, circle_end, id});
    } else {
      to_evaluate.erase({circ, circle_start, id});
      to_evaluate.erase({circ, circle_end, id});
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

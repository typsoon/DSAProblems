#include <bits/stdc++.h>

using namespace std;

int z;

enum event_type { segment_start = 0, vertical = 1, segment_end = 2 };

struct segment_data {
  int x, y;
  int l;
};

typedef tuple<segment_data, event_type, int> event;

bool have_intersection(const vector<event> &events) {
  set<tuple<int, int>> evaluated;

  for (auto e : events) {
    auto seg_data = get<0>(e);
    auto [x, y, l] = seg_data;

    auto e_type = get<1>(e);
    auto id = get<2>(e);

    switch (e_type) {
    case segment_start:
      evaluated.insert({y, id});
      break;

    case segment_end:
      evaluated.erase({y, id});
      break;

    case vertical:
      auto l_b = evaluated.lower_bound({y, -200});

      if (l_b != evaluated.end()) {
        auto found_y = get<0>(*l_b);
        if (found_y <= y + l) {
          return true;
        }
      }
    }
  }

  return false;
}

vector<event> shorten(const vector<event> &events, int val) {
  vector<event> answer;
  answer.reserve(events.size());

  for (const auto &event : events) {
    auto seg_data = get<0>(event);
    auto e_type = get<1>(event);
    auto id = get<2>(event);

    if (seg_data.l < 2 * val) {
      continue;
    }
    seg_data.l -= 2 * val;

    switch (e_type) {
    case segment_start:
      seg_data.x += val;
      // cerr << seg_data.x << '\n';
      break;

    case segment_end:
      seg_data.x -= val;
      // cerr << seg_data.x << '\n';
      break;

    case vertical:
      seg_data.y += val;
    }

    answer.push_back({seg_data, e_type, id});
  }

  sort(answer.begin(), answer.end(), [](const event &a, const event &b) {
    segment_data a_d = get<0>(a), b_d = get<0>(b);
    event_type a_tp = get<1>(a), b_tp = get<1>(b);

    return (make_tuple(a_d.x, a_tp) < make_tuple(b_d.x, b_tp));
  });

  return answer;
}

int binsearch(const vector<event> &events, int l = 0, int r = 1e9 + 7) {
  int s;
  while (l != r) {
    s = (l + r + 1) / 2;

    if (have_intersection(shorten(events, s))) {
      l = s;
    } else {
      r = s - 1;
    }
  }

  return l;
}

int main() {
  cin >> z;

  while (z--) {
    int n, m;

    cin >> n >> m;

    vector<event> events;

    for (int i = 0; i < n; i++) {
      int x, y, l;
      cin >> x >> y >> l;

      events.push_back({{x, y, l}, vertical, i});
    }

    for (int i = 0; i < m; i++) {
      int x, y, l;
      cin >> x >> y >> l;

      events.push_back({{x, y, l}, segment_start, i + n});
      events.push_back({{x + l, y, l}, segment_end, i + n});
    }

    cout << binsearch(events) << '\n';
  }
  return 0;
}

#include <bits/stdc++.h>

using namespace std;

#define long int64_t

int z;

struct point {
  int x;
  int y;

  pair<long, long> get_delta(const point &p0) const {
    return {(p0.x - x), (p0.y - y)};
  }

  pair<long, long> abs_delta(const point &p0) const {
    auto delta = get_delta(p0);
    return {llabs(delta.first), llabs(delta.second)};
  }
};

bool operator==(const point &a, const point &b) {
  return a.x == b.x && a.y == b.y;
}

long det(const point &a, const point &b, const point &c) {
  auto b_d = b.get_delta(a);
  auto c_d = c.get_delta(a);
  return b_d.first * c_d.second - b_d.second * c_d.first;

  // auto positive = a.x * b.y + b.x * c.y + c.x * a.y;
  // auto negative = b.y * c.x + c.y * a.x + a.y * b.x;
  //
  // return positive - negative;
}

short ccw(const point &a, const point &b, const point &c) {
  auto dt = det(a, b, c);
  if (dt == 0) {
    return 0;
  }

  return dt < 0 ? -1 : 1;
}

// int dist_square(const point &a, const point &b) {
//   int x_dif = a.x - b.x;
//   int y_dif = a.y - b.y;
//   return x_dif * x_dif + y_dif * y_dif;
// }

size_t get_lowest_idx(const vector<point> &points) {
  auto iter = min_element(points.begin(), points.end(), [](auto &a, auto &b) {
    return a.y < b.y || (a.y == b.y && a.x < b.x);
  });

  return iter - points.begin();
}

vector<point> sort_points(const vector<point> &points_im) {
  auto p0 = points_im[0];

  vector<size_t> to_be_sorted(points_im.size());
  iota(to_be_sorted.begin(), to_be_sorted.end(), 0);

  sort(to_be_sorted.begin() + 1, to_be_sorted.end(),
       [p0, &points_im](auto &a, auto &b) {
         auto &a_pt = points_im[a], &b_pt = points_im[b];
         auto cw_val = ccw(p0, a_pt, b_pt);

         return cw_val == 1 ||
                (cw_val == 0 && a_pt.abs_delta(p0) < b_pt.abs_delta(p0));
       });

  vector<point> answer(points_im.size());
  for (size_t i = 0; i < points_im.size(); i++) {
    answer[i] = points_im[to_be_sorted[i]];
  }

  return answer;
}

stack<point> convex_hull(const vector<point> &points_im) {
  // auto p0_idx = get_lowest_idx(points_im);
  auto points = sort_points(points_im);

  stack<point> answer;
  point buffer;
  for (int i = 0; i < 1; i++) {
    answer.push(points[i]);
  }

  size_t i = 2;
  while (ccw(answer.top(), points[i - 1], points[i]) == 0) {
    i++;
  }
  answer.push(points[i - 1]);
  buffer = points[i];
  i++;

  for (; i < points.size(); i++) {
    while (ccw(answer.top(), buffer, points[i]) <= 0) {
      buffer = answer.top();
      answer.pop();
    }

    answer.push(buffer);
    buffer = points[i];
  }

  while (ccw(answer.top(), buffer, points[0]) == 0) {
    answer.pop();
  }

  answer.push(buffer);

  return answer;
}

long get_doubled_area(const vector<point> &points_im) {
  if (points_im.size() < 3) {
    return 0;
  }
  auto points = sort_points(points_im);

  long answer = 0;

  point p0 = points[0];

  for (size_t i = 2; i < points.size(); i++) {
    answer += llabs(det(p0, points[i - 1], points[i]));
  }

  return answer;
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;

  while (z--) {
    int n;

    cin >> n;
    vector<point> points(n);
    for (int i = 0; i < n; i++) {
      cin >> points[i].x >> points[i].y;
    }

    if (points.size() < 3) {
      cout << 0 << '\n';
      continue;
    }

    auto idx = get_lowest_idx(points);
    swap(points[idx], points[0]);

    auto hull = convex_hull(points);
    vector<point> hull_vectorized;
    while (!hull.empty()) {
      hull_vectorized.push_back(hull.top());
      hull.pop();
    }

    cout << get_doubled_area(hull_vectorized) << '\n';
  }

  return 0;
}

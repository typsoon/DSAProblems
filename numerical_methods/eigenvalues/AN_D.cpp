#include <bits/stdc++.h>
#include <cmath>
#include <utility>

using namespace std;

#define int long long

using num_t = long double;

pair<int, int> count_ab(const string &s) {
  int a = 0, b = 0;

  for (auto c : s) {
    if (c == 'a') {
      a++;
    } else {
      b++;
    }
  }
  return {a, b};
}

template <typename T = num_t, typename U = int> struct two_x_two_matrix {
  U a, b, c, d;

  two_x_two_matrix(const pair<U, U> &f, const pair<U, U> &s) {
    (a = f.first);
    (b = s.first);
    (c = f.second);
    (d = s.second);
  }

  U delta() const {
    auto a_min_d = a - d;
    return a_min_d * a_min_d + 4 * b * c;
  }
};

optional<num_t> is_eigenvector(const two_x_two_matrix<> &m,
                               const pair<int, int> &intr) {
  auto [x, y] = intr;

  auto next_x = m.a * x + m.b * y;
  auto next_y = m.c * x + m.d * y;

  if (next_x * y == next_y * x) {
    if (x) {
      return static_cast<num_t>(next_x) / x;
    } else {
      return static_cast<num_t>(next_y) / y;
    }
  }
  return {};
}

optional<num_t> get_answer(const two_x_two_matrix<> &m,
                           const pair<int, int> &intr) {
  auto is_eigen = is_eigenvector(m, intr);
  if (is_eigen.has_value()) {
    return is_eigen.value();
  }

  if (m.a || m.d) {
    int sum = m.a + m.d;
    return (sum + sqrtl(m.delta())) / 2.0;
  }

  if (m.b == m.c) {
    return m.c;
  }

  // if b*y/(c*x) = x/y

  auto [x, y] = intr;

  auto next_size = (m.b * y + m.c * x);
  if (x * x * m.c == y * y * m.b) {
    return static_cast<num_t>(next_size) / (x + y);
  }

  return {};
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  int z;
  cin >> z;

  while (z--) {
    string a, b, intr;

    cin >> a >> b >> intr;

    auto first_row = count_ab(a);
    auto second_row = count_ab(b);
    auto intr_pr = count_ab(intr);

    auto matr = two_x_two_matrix(first_row, second_row);

    auto answer = get_answer(matr, intr_pr);

    if (answer.has_value() && !isnan(answer.value()) && !(answer.value() < 1)) {
      std::cout.precision(9);
      std::cout.setf(std::ios::fixed, std::ios::floatfield);
      cout << answer.value() << '\n';
    } else {
      cout << "NIE\n";
    }
  }

  return 0;
}

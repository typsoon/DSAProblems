#include <bits/stdc++.h>

using namespace std;

using num_t = long double;

constexpr num_t eps = 1e-8;
template <typename T = num_t> struct point {
  T x, y;

  point operator*(T val) { return {x * val, y * val}; }

  point operator-(point<> other) { return {x - other.x, y - other.y}; }

  void fix() {
    if (fabsl(x) < eps) {
      x = 0;
    }

    if (fabsl(y) < eps) {
      y = 0;
    }
  }
};

point<> get_gradient(num_t x, num_t y, num_t A, num_t B) {
  num_t dif = x / 2 - y;
  return {2 * x + A - sinl(dif) / 2, 2 * y + B + sinl(dif)};
}

point<> gradient_descent(num_t A, num_t B) {
  constexpr int iterations = 100000;

  num_t alpha = 1e-1;

  point<> answer = {0.7, -1};

  for (int i = 0; i < iterations; i++) {
    answer = answer - get_gradient(answer.x, answer.y, A, B) * alpha;

    alpha *= 0.999;
  }

  return answer;
}

int main(int argc, char *argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  int z;
  cin >> z;

  while (z--) {
    num_t A, B;
    cin >> A >> B;

    auto answer = gradient_descent(A, B);

    answer.fix();
    std::cout.precision(6);
    std::cout.setf(std::ios::fixed, std::ios::floatfield);
    cout << answer.x << ' ' << answer.y << '\n';
  }

  return 0;
}

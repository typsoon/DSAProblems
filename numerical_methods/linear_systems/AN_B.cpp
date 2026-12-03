#include <bits/stdc++.h>
#include <cassert>
#include <vector>

using namespace std;

using num_t = long double;

typedef vector<vector<num_t>> matrix;

template <typename T> T my_abs(T num) { return num < 0 ? -num : num; }

tuple<matrix, matrix, vector<int>> get_lu(matrix A, int n) {
  matrix L(n, vector<num_t>(n, 0));
  vector<int> Pinv(n);
  iota(Pinv.begin(), Pinv.end(), 0);

  for (auto col = 0; col < n; col++) {
    auto y = A[col][col];

    auto m = col;
    auto max_abs = my_abs(y);
    for (auto row = col + 1; row < n; row++) {
      const auto tmp = my_abs(A[row][col]);
      if (tmp > max_abs) {
        max_abs = tmp;
        m = row;
      }
    }

    for (auto i = 0; i < n; i++) {
      swap(A[m][i], A[col][i]);
    }

    for (int i = 0; i < col; i++) {
      swap(L[col][i], L[m][i]);
    }

    swap(Pinv[col], Pinv[m]);

    y = A[col][col];
    L[col][col] = 1;
    for (auto row = col + 1; row < n; row++) {
      auto l = A[row][col];

      auto div = l ? l / y : 0;
      L[row][col] = div;

      for (auto i = 0; i < n; i++) {
        A[row][i] -= div * A[col][i];
      }
    }
  }

  return {L, A, Pinv};
}

vector<num_t> get_y(const matrix &L, vector<num_t> &b, int n) {
  vector<num_t> answer(n, 0);

  answer[0] = b[0];
  for (auto i = 1; i < n; i++) {
    answer[i] = b[i];
    for (auto j = i - 1; j >= 0; j--) {
      answer[i] -= answer[j] * L[i][j];
    }
  }

  return answer;
}

vector<num_t> get_x(const matrix &U, vector<num_t> &b, int n) {
  vector<num_t> answer(n, 0);

  answer[n - 1] = b[n - 1];
  for (auto i = n - 1; i >= 0; i--) {
    answer[i] = b[i];
    for (auto j = i + 1; j < n; j++) {
      answer[i] -= answer[j] * U[i][j];
    }
    answer[i] /= U[i][i];
  }

  return answer;
}

template <typename T>
vector<T> permute(const vector<T> &source, vector<int> &P) {
  assert(P.size() == source.size());
  vector<T> answer(P.size());

  for (auto i = 0; i < P.size(); i++) {
    answer[i] = source[P[i]];
  }

  return answer;
}

template <typename T>
vector<T> permuteinv(const vector<T> &source, vector<int> &P) {
  assert(P.size() == source.size());
  vector<T> answer(P.size());

  for (auto i = 0; i < P.size(); i++) {
    answer[P[i]] = source[i];
  }

  return answer;
}

int main(int argc, char *argv[]) {
  int z;

  cin >> z;
  while (z--) {
    int n;
    cin >> n;

    vector<vector<num_t>> A(n, vector<num_t>(n));
    for (auto row = 0; row < n; row++) {
      for (auto col = 0; col < n; col++) {
        cin >> A[row][col];
      }
    }

    auto [L, U, Pinv] = get_lu(A, n);

    int m;
    cin >> m;

    while (m--) {
      vector<num_t> b(n);

      for (auto i = 0; i < n; i++) {
        cin >> b[i];
      }

      auto bperm = permute(b, Pinv);

      auto y = get_y(L, bperm, n);
      auto x = get_x(U, y, n);

      // x = permuteinv(x, Pinv);

      for (int i = 0; i < n; i++) {
        std::cout.precision(10);
        std::cout.setf(std::ios::fixed, std::ios::floatfield);
        cout << x[i] << ' ';
      }
      cout << '\n';
    }
  }

  return 0;
}

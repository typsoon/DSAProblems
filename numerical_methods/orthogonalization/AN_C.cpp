#include <bits/stdc++.h>

using namespace std;

using num_t = long double;
using matrix = vector<vector<num_t>>;

template <typename T> T scalar_prod(const vector<T> &a, const vector<T> &b) {
  T ans = 0;
  for (int i = 0; i < a.size(); i++) {
    ans += a[i] * b[i];
  }
  return ans;
}

template <typename T> T norm(const vector<T> &v) { return scalar_prod(v, v); }

template <typename T> void div_vec(vector<T> &v, T by_what) {
  for (auto &el : v) {
    el /= by_what;
  }
}

vector<vector<num_t>> ortho_basis(const vector<vector<num_t>> &vctrs) {
  auto v_cp = vctrs;
  vector<vector<num_t>> answer;

  answer.push_back(vctrs.front());
  div_vec(answer.front(), sqrtl(norm(answer.front())));

  for (int i = 1; i < vctrs.size(); i++) {
    auto v = vctrs[i];

    for (int j = 0; j < i; j++) {
      auto prod = scalar_prod(answer[j], v);

      for (int tmp = 0; tmp < v.size(); tmp++) {
        v[tmp] -= prod * answer[j][tmp];
      }
    }

    div_vec(v, sqrtl(norm(v)));
    answer.push_back(v);
  }

  return answer;
}

int main(int argc, char *argv[]) {
  int z;

  cin >> z;

  while (z--) {
    int n, k;
    cin >> n >> k;

    matrix A(k, vector<num_t>(n));
    for (int row = 0; row < k; row++) {
      for (int col = 0; col < n; col++) {
        cin >> A[row][col];
      }
    }

    auto basis = ortho_basis(A);
    for (auto &&vec : basis) {
      auto nrm = norm(vec);
      // div_vec(vec, sqrtl(nrm));
    }

    for (int row = 0; row < k; row++) {
      for (int col = 0; col < n; col++) {
        std::cout.precision(10);
        std::cout.setf(std::ios::fixed, std::ios::floatfield);
        cout << basis[row][col] << ' ';
      }
      cout << '\n';
    }
  }

  return 0;
}

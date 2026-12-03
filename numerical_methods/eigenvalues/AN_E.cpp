#include <bits/stdc++.h>
#include <cstddef>

using namespace std;

using num_t = long double;
using matrix = vector<vector<num_t>>;

template <typename T> T scalar_prod(const vector<T> &a, const vector<T> &b) {
  T ans = 0;
  for (uint i = 0; i < a.size(); i++) {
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

void transpose(matrix &m) {
  auto row_cnt = m.size();

  for (uint i = 0; i < row_cnt; i++) {
    for (uint col = 0; col < i; col++) {
      swap(m[i][col], m[col][i]);
    }
  }
}

pair<matrix, matrix> get_QR(const vector<vector<num_t>> &vctrs_pre_tr) {
  auto vctrs = vctrs_pre_tr;
  transpose(vctrs);

  vector<vector<num_t>> Q;
  vector<vector<num_t>> R(vctrs.size(), vector<num_t>(vctrs.size()));

  for (uint row = 0; row < vctrs.size(); row++) {
    auto v = vctrs[row];
    auto nrm_sqrt = sqrtl(norm(v));
    div_vec(v, nrm_sqrt);

    for (uint tmp = row + 1; tmp < vctrs.size(); tmp++) {
      auto prod = scalar_prod(vctrs[tmp], v);
      R[row][tmp] = prod;

      auto &vc = vctrs[tmp];
      for (uint i = 0; i < vc.size(); i++) {
        vc[i] -= prod * v[i];
      }
    }

    R[row][row] = nrm_sqrt;
    Q.push_back(v);
  }

  transpose(Q);

  return {Q, R};
}

matrix mat_mul(const matrix &a, const matrix &b) {
  matrix answer(a.size(), vector<num_t>(b.front().size(), 0));

  for (size_t row = 0; row < answer.size(); row++) {
    for (size_t i = 0; i < b.front().size(); i++) {
      for (size_t col = 0; col < b.front().size(); col++) {
        answer[row][col] += a[row][i] * b[i][col];
      }
    }
  }

  return answer;
}

constexpr double epsilon = 1e-9;
constexpr int iter_cnt = 1000;

bool did_converge(const matrix &m) {
  num_t sum = 0;

  for (uint row = 0; row < m.size(); row++) {
    for (uint col = 0; col < row; col++) {
      sum += fabsl(m[row][col] * m[col][row]);
    }
  }

  return sum < epsilon;
}

vector<num_t> QR_method(const matrix &m) {
  auto act_m = m;

  // for (int i = 0; i < iter_cnt; i++) {
  while (!did_converge(act_m)) {
    auto [q, r] = get_QR(act_m);

    act_m = mat_mul(r, q);
  }

  vector<num_t> answer(m.size());
  for (size_t i = 0; i < answer.size(); i++) {
    answer[i] = act_m[i][i];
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
    int n;
    cin >> n;

    matrix m(n, vector<num_t>(n));

    for (auto row = 0; row < n; row++) {
      for (auto col = 0; col < n; col++) {
        cin >> m[row][col];
      }
    }

    auto answer = QR_method(m);

    for (auto &val : answer) {
      std::cout.precision(8);
      std::cout.setf(std::ios::fixed, std::ios::floatfield);
      cout << val << " ";
    }

    cout << '\n';
  }

  return 0;
}

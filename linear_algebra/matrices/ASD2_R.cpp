#include <bits/stdc++.h>
#include <ios>
#include <iostream>
#include <valarray>

using namespace std;

template <typename T> struct identity;
template <> struct identity<int> {
  static const int mul = 1;
};

template <int N> struct modulo_int {
  int val;

  modulo_int<N> operator+(const modulo_int<N> &b) const {
    return (val + b.val) % N;
  }
  modulo_int<N> &operator+=(const modulo_int<N> &b) {
    val = (val + b.val) % N;
    return *this;
  }

  modulo_int<N> operator*(const modulo_int<N> &b) const {
    return (val * b.val) % N;
  }

  modulo_int(int val = 0) : val(val % N) {}
};

template <int T> struct identity<modulo_int<T>> {
  static const modulo_int<T> mul;
};

template <int T> modulo_int<T> const identity<modulo_int<T>>::mul = 1;

template <typename T> struct matrix {
  vector<vector<T>> data;
  int size;

  static matrix<T> identity_matrix(int size) {
    auto answer = matrix<T>(size, 0);
    for (int i = 0; i < size; i++) {
      answer[i][i] = identity<T>::mul;
    }
    return answer;
  };

  matrix(int n, T def_val) : data(n, vector<T>(n, def_val)), size(n) {}

  vector<T> &operator[](int idx) { return data[idx]; }
  const std::vector<T> &operator[](int idx) const { return data[idx]; }
};

template <typename T>
matrix<T> operator*(const matrix<T> &a, const matrix<T> &b) {
  auto answer = matrix<T>(a.size, 0);

  auto n = a.size;
  for (int row = 0; row < n; row++) {
    for (int col = 0; col < n; col++) {
      for (int i = 0; i < n; i++) {
        answer[row][col] += a[row][i] * b[i][col];
      }
    }
  }

  return answer;
}

template <typename T> matrix<T> fast_power(const matrix<T> &a, int power) {
  auto apow = a;
  auto x = matrix<T>::identity_matrix(a.size);

  while (power) {
    if (power % 2) {
      x = x * apow;
    }

    apow = apow * apow;
    power /= 2;
  }
  return x;
}

// using my_modulo_int = modulo_int<1000>;
typedef modulo_int<1000> my_modulo_int;

int z;

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;

  while (z--) {
    int k, m;

    cin >> k >> m;

    matrix<my_modulo_int> initial_matrix(k, 0);
    for (int i = 0; i < k; i++) {
      int temp;
      cin >> temp;
      initial_matrix[0][i] = temp;
    }

    for (int i = 0; i < k - 1; i++) {
      initial_matrix[i + 1][i] = 1;
    }

    vector<my_modulo_int> initial_vector(k);
    for (auto &&el : initial_vector) {
      int temp;
      cin >> temp;
      el = temp;
    }

    auto final_matrix = fast_power(initial_matrix, m - 1);
    valarray<my_modulo_int> last_row(final_matrix[k - 1].data(), k);

    my_modulo_int answer = 0;
    for (int i = 0; i < k; i++) {
      answer += last_row[i] * initial_vector[i];
    }

    cout << setw(3) << setfill('0') << answer.val << '\n';
  }

  return 0;
}

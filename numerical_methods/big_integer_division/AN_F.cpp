#pragma once
// Oryginalne ĹşrĂłdĹo: KACTL,
// https://github.com/kth-competitive-programming/kactl Poprawki: K. PotÄpa,
// K. PiĂłro, B. Podkanowicz, L. Duraj

#include <vector>
using ll = long long;
using Vi = std::vector<int>;
using Pii = std::pair<int, int>;
using std::max;
using std::vector;
#define mp make_pair
#define pb push_back
#define x first
#define y second
#define rep(i, b, e) for (int i = (b); i < (e); i++)
#define each(a, x) for (auto &a : (x))
#define all(x) (x).begin(), (x).end()
#define sz(x) int((x).size())

// Number Theoretic Tranform (NTT)
// For functions below you can choose 2 params:
// 1. M - prime modulus that MUST BE of form
// a*2Ëk+1, computation is done in Z_M
// 2. R - generator of Z_M
// Modulus often seen on Codeforces:
// M = (119<<23)+1, R = 62; M is 998244353
// Parameters for ll computation with CRT:
// M = (479<<21)+1, R = 62; M is > 10Ë9
// M = (483<<21)+1, R = 62; M is > 10Ë9

inline ll modPow(ll a, ll e, ll m) {
  ll t = 1 % m;
  while (e) {
    if (e % 2)
      t = t * a % m;
    e /= 2;
    a = a * a % m;
  } // 66ca
  return t;
} // 1973

// Compute DFT over Z_M with generator R.
// Input size must be power of 2; O(n lg n)
// Input is expected to be in range [0;MOD)!
// dit == true <=> inverse transform * 2Ën
// (without normalization)
template <ll M, ll R, bool dit> void ntt(vector<ll> &a) {
  static vector<ll> w(2, 1);
  int n = sz(a);
  for (int k = sz(w); k < n; k *= 2) {
    w.resize(n, 1);
    ll c = modPow(R, M / 2 / k, M);
    if (dit)
      c = modPow(c, M - 2, M);
    rep(i, k + 1, k * 2) w[i] = w[i - 1] * c % M;
  } // 0d98

  for (int t = 1; t < n; t *= 2) {
    int k = (dit ? t : n / t / 2);
    for (int i = 0; i < n; i += k * 2)
      rep(j, 0, k) {
        ll &c = a[i + j], &d = a[i + j + k];
        ll e = w[j + k], f = d;
        d = (dit ? c - (f = f * e % M) : (c - f) * e % M);
        if (d < 0)
          d += M;
        if ((c += f) >= M)
          c -= M;
      } // e4a6
  } // 8d38
} // 01f5

// Convolve a and b mod M (R is generator),
// store result in a; time: O(n lg n), 3x NTT
// Input is expected to be in range [0;MOD)!
template <ll M = (119 << 23) + 1, ll R = 62>
void convolve(vector<ll> &a, vector<ll> b) {
  int len = max(sz(a) + sz(b) - 1, 0);
  int n = 1 << (32 - __builtin_clz(len));
  ll t = modPow(n, M - 2, M);
  a.resize(n);
  b.resize(n);
  ntt<M, R, 0>(a);
  ntt<M, R, 0>(b);
  rep(i, 0, n) a[i] = a[i] * b[i] % M * t % M;
  ntt<M, R, 1>(a);
  a.resize(len);
} // 4b4d

inline ll egcd(ll a, ll b, ll &x, ll &y) {
  if (!a)
    return x = 0, y = 1, b;
  ll d = egcd(b % a, a, y, x);
  x -= b / a * y;
  return d;
} // 23c8

// Convolve a and b with 64-bit output,
// store result in a; time: O(n lg n), 6x NTT
// Input is expected to be non-negative!
inline void convLong(vector<ll> &a, vector<ll> b) {
  const ll M1 = (479 << 21) + 1, M2 = (483 << 21) + 1;
  const ll MX = M1 * M2, R = 62;
  vector<ll> c = a, d = b;
  each(k, a) k %= M1;
  each(k, b) k %= M1;
  each(k, c) k %= M2;
  each(k, d) k %= M2;
  convolve<M1, R>(a, b);
  convolve<M2, R>(c, d);
  ll x, y;
  egcd(M1, M2, x, y);
  rep(i, 0, sz(a)) {
    a[i] += (c[i] - a[i]) * x % M2 * M1;
    if ((a[i] %= MX) < 0)
      a[i] += MX;
  } // 2279
} // ef93

const ll BASE = 10000;
const ll BLOG = 4;

inline vector<ll> convert(vector<int> &a) {
  vector<ll> z;
  int t = 1;
  for (unsigned int i = 0; i < a.size(); i++) {
    if (i % BLOG == 0) {
      z.push_back(0);
      t = 1;
    }
    z.back() += a[i] * t;
    t *= 10;
  }
  return z;
}

inline vector<int> fastmul(vector<int> &a, vector<int> &b) {
  vector<ll> z = convert(a);
  vector<ll> w = convert(b);
  convLong(z, w);
  unsigned int i = 0;
  while (i < z.size()) {
    int c = z[i] / BASE;
    if (c > 0 && i + 1 >= z.size())
      z.push_back(0);
    if (c > 0)
      z[i + 1] += c;
    z[i] %= BASE;
    i++;
  }
  vector<int> ans;
  for (auto x : z) {
    for (int j = 0; j < BLOG; j++) {
      ans.push_back(x % 10);
      x /= 10;
    }
  }
  while (ans.size() > 1 && ans.back() == 0)
    ans.pop_back();
  return ans;
}


#include <algorithm>
#include <cassert>
#include <ios>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

constexpr auto MOD = 10;

template <typename T> struct number;

template <typename T = int> struct number {
  std::vector<T> rev_digits;

  void print() const {
    for (int i = rev_digits.size() - 1; i >= 0; i--) {
      cout << rev_digits[i];
    }
    cout << "\n";
  }

  template <typename U>
  friend number<U> operator*(const number<U> &, const number<U> &);

  template <typename U>
  friend number<U> mutable_mul(const number<U> &&, const number<U> &&);

  number<T> &operator=(const number<T> &number) {
    rev_digits = number.rev_digits;
    return *this;
  }

  number<T> &operator=(number<T> &&number) {
    rev_digits = std::move(number.rev_digits);
    return *this;
  }

  int digits_count() const { return rev_digits.size(); }

private:
  /// -1 if a < b, 0 if a == b, 1 if a > b
  char spaceship(const number<T> &num) const {
    if (digits_count() > num.digits_count()) {
      return 1;
    } else if (digits_count() < num.digits_count()) {
      return -1;
    } else {
      for (int i = digits_count() - 1; i >= 0; i--) {
        if (rev_digits[i] < num.rev_digits[i]) {
          return -1;
        } else if (rev_digits[i] > num.rev_digits[i]) {
          return 1;
        }
      }
    }
    return 0;
  }

public:
  bool operator<(const number<T> &num) const { return spaceship(num) == -1; }
  bool operator==(const number<T> &num) const { return spaceship(num) == 0; }
  bool operator>(const number<T> &num) const { return spaceship(num) == 1; }
  bool operator>=(const number<T> &num) { return spaceship(num) >= 0; }
  bool operator<=(const number<T> &num) { return spaceship(num) <= 0; }

  number(const number<T> &number) : rev_digits(number.rev_digits) {}
  number(number<T> &&number) : rev_digits(number.rev_digits) {}

  explicit number(const vector<T> &digits = {}) : rev_digits(digits) {
    reverse(rev_digits.begin(), rev_digits.end());
  }

  void sh_left_by_power_of_ten(int k) {
    rev_digits.insert(rev_digits.begin(), k, 0);
  }

  void sh_right_by_power_of_ten(int k) {
    if (k >= digits_count()) {
      rev_digits = {0};
      return;
    }
    rev_digits.erase(rev_digits.begin(), rev_digits.begin() + k);
  }
};

template <typename T> number<T> mutable_mul(number<T> &&a, number<T> &&b) {
  number<T> answer;
  answer.rev_digits = fastmul(a.rev_digits, b.rev_digits);
  return answer;
}

template <typename T>
number<T> operator*(const number<T> &a, const number<T> &b) {
  number<T> a_cp, b_cp;
  a_cp.rev_digits = a.rev_digits;
  b_cp.rev_digits = b.rev_digits;

  // return std::move(a_cp) * std::move(b_cp);
  return mutable_mul(std::move(a_cp), std::move(b_cp));
}

template <typename T> number<T> operator*(const number<T> &a, number<T> &&b) {
  number<T> a_cp(a);
  return mutable_mul(std::move(a_cp), std::move(b));
}

template <typename T> number<T> operator*(number<T> &&a, const number<T> &b) {
  number<T> b_cp(b);
  return mutable_mul(std::move(a), std::move(b_cp));
}

template <typename T> number<T> operator*(number<T> &&a, number<T> &&b) {
  return mutable_mul(a, b);
}

template <typename T>
number<T> operator+(const number<T> &a, const number<T> &b) {
  vector<T> answer_digits;

  const vector<T> *shorter = &a.rev_digits, *longer = &b.rev_digits;
  if (a.rev_digits.size() > b.rev_digits.size()) {
    swap(shorter, longer);
  }

  T carry = 0;
  unsigned int i = 0;
  for (i = 0; i < shorter->size(); i++) {
    auto digit = (*shorter)[i] + (*longer)[i] + carry;
    carry = digit / MOD;
    digit = digit % MOD;

    answer_digits.push_back(digit);
  }

  for (; i < longer->size(); i++) {
    auto digit = (*longer)[i] + carry;
    carry = digit / MOD;
    digit = digit % MOD;

    answer_digits.push_back(digit);
  }

  if (carry) {
    answer_digits.push_back(carry);
  }

  number<T> answer_num;
  answer_num.rev_digits = answer_digits;
  return answer_num;
}

template <typename T>
number<T> operator-(const number<T> &a, const number<T> &b) {
  vector<T> answer_digits;
  answer_digits.reserve(max(a.digits_count(), b.digits_count()));
  const vector<T> &A = a.rev_digits;
  const vector<T> &B = b.rev_digits;

  T borrow = 0;
  for (size_t i = 0; i < A.size(); ++i) {
    T digit_a = A[i];
    T digit_b = (i < B.size() ? B[i] : 0);
    T digit = digit_a - digit_b - borrow;

    if (digit < 0) {
      digit += MOD;
      borrow = 1;
    } else {
      borrow = 0;
    }
    answer_digits.push_back(digit);
  }

  while (answer_digits.size() > 1 && answer_digits.back() == 0) {
    answer_digits.pop_back();
  }

  number<T> answer_num;
  answer_num.rev_digits = answer_digits;
  return answer_num;
}

using namespace std;

// x_(n+1) = 2x_n - Bx_n^2
// Calculate 10^k * x_i
// Requirements: k > 0
template <typename T = int>
number<T> newtons_method(const number<T> &B, int k, int i) {
  const number<T> two({2});

  auto len = k - 5 - B.digits_count();
  number<T> act(vector<T>(max(len, 1), 0));
  act.rev_digits.back() = 1;

  auto two_power = two;
  two_power.sh_left_by_power_of_ten(k);

  for (int cntr = 0; cntr < i; cntr++) {
    // cout << "x_" << cntr << ": ";
    // auto act_cp = act;
    // act_cp.sh_right_by_power_of_ten(k - 8);
    // act_cp.print();
    // cout << '\n';

    act = act * std::move((two_power - std::move(B * act)));
    act.sh_right_by_power_of_ten(k);
  }

  return act;
}

constexpr int iter_cnt = 50;

template <typename T>
number<T> correct_guessed_answer(const number<T> &A, const number<T> &B,
                                 const number<T> &guessed_answer) {
  const number<T> one({1});

  auto floor_times_B = B * guessed_answer;
  auto answer = guessed_answer;
  auto A_minus_B = A - B;

  constexpr auto treeshold = 3;
  auto iterations_count = 0;

  while (!(floor_times_B > A_minus_B) && iterations_count < treeshold) {
    answer = answer + one;
    floor_times_B = floor_times_B + B;
    iterations_count++;
  }

  while (floor_times_B > A && iterations_count < treeshold) {
    answer = answer - one;
    floor_times_B = floor_times_B - B;
    iterations_count++;
  }

  if (iterations_count >= treeshold) {
    return floor_times_B;
    throw "We are too far from answer";
  }

  return answer;
}

template <typename T> number<T> solve(const number<T> &A, const number<T> &B) {
  auto mx_size = max(A.rev_digits.size(), B.rev_digits.size());
  auto k = 4 * mx_size;

  auto newt_res = newtons_method(B, k, iter_cnt);

  auto guessed_answer = newt_res * A;
  guessed_answer.sh_right_by_power_of_ten(k);

  // guessed_answer.print();

  return correct_guessed_answer(A, B, guessed_answer);
}

int main(int argc, char *argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  string A, B;

  cin >> A >> B;

  vector<int> A_vec, B_vec;
  for (auto d : A) {
    A_vec.push_back(d - '0');
  }

  for (auto d : B) {
    B_vec.push_back(d - '0');
  }

  number<> A_num(A_vec), B_num(B_vec);

  number<> res = solve(A_num, B_num);

  res.print();
  // number<> a({1, 2, 3}), b({2, 3});

  // cout << (a < b) << ' ' << (a > b) << ' ' << (a == b) << ' ' << (b == b)
  //      << '\n';
  //
  // a.print();
  // b.print();
  //
  // auto c = a + b;
  // auto d = b * (a + b);
  //
  // c.print();
  // d.print();
  // d.shl_by_power_of_ten(10);
  // d.print();
  // d.sh_right_by_power_of_ten(7);
  // d.print();
  // d = d - a;
  // d.print();

  return 0;
}

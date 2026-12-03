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
#include <iostream>
#include <vector>

using namespace std;

#define ll long long
#define ld long double
#define endl "\n";

#define vint vector<int>

enum SIGN { POS, NEG };

SIGN operator*(SIGN a, SIGN b) {
  if (a == b)
    return POS;
  return NEG;
}
SIGN operator-(const SIGN &a) {
  if (a == POS)
    return NEG;
  return POS;
}

// how accurate must be addition and subtraction of reals // 10^PRECISION
// typically dig(A) + const or 2*dig(A)
int PRECISION = 10;

// implementation of a real numer using base 10
// tho we implement it in a way that supposes there will be never real r > 1
// so we skip a lot of work
// so here LEADING ZEROES are mandatory
// we write 0.[real] without first zero
struct real {
  vint vec;
  SIGN sign;

  real(vint v = {0}, SIGN s = POS) : sign(s), vec(v) {}
};

// cuts the number of digits to match precision
// useful after addition and multiplication
// which can change vector's length
void normalize(real &a) {
  if (a.vec.size() <= PRECISION)
    return;
  a.vec = {a.vec.end() - PRECISION, a.vec.end()};
}

void swap(real &a, real &b) {
  real t = a;
  a = b;
  b = t;
}

vint trim(const vint &vec) {
  vint res = vec;
  while (!res.empty() and res.back() == 0)
    res.pop_back();
  if (res.empty())
    res = {0};
  return res;
}

real operator*(const real &x, const real &y) {
  real res;

  res.sign = x.sign * y.sign;

  ll xexp = x.vec.size(), yexp = y.vec.size();
  vint xx = trim(x.vec), yy = trim(y.vec);

  vint xy = fastmul(xx, yy);

  while (xy.size() < xexp + yexp)
    xy.push_back(0);

  res = {xy};

  normalize(res);
  return res;
}

real operator-(const real &a) {
  real res = a;
  res.sign = -res.sign;
  return res;
}

bool operator<(const real &a, const real &b) {
  if (a.sign != b.sign)
    return a.sign > b.sign;

  int res = 0;

  // 1 if b > a || 0 if a == b || -1 if a > b
  int K = min(a.vec.size(), b.vec.size());
  int i;

  int A = a.vec.size() - 1, B = b.vec.size() - 1;

  bool ans = false;

  for (i = 0; i < K; i++) {
    if (a.vec[A - i] < b.vec[B - i]) {
      res = 1;
      ans = true;
      break;
    }
    if (a.vec[A - i] > b.vec[B - i]) {
      res = -1;
      ans = true;
      break;
    }
  }
  i++;
  if (!ans)
    while (i < a.vec.size()) {
      if (a.vec[A - i] > 0) {
        res = -1;
        ans = true;
        break;
      }
      ++i;
    }
  if (!ans)
    while (i < b.vec.size()) {
      if (b.vec[B - i] > 0) {
        res = 1;
        ans = true;
        break;
      }
      ++i;
    }

  if (a.sign == NEG) {
    res = -res;
  }
  return res == 1;
}
bool operator>(const real &a, const real &b) { return b < a; }
bool operator==(const real &a, const real &b) { return !(a < b) && !(b < a); }

vint subtract(const vint &a, const vint &b) {
  int n = a.size();
  int m = b.size();

  vint res(n, 0);

  int borrow = 0;

  for (int i = 0; i < n; i++) {
    int da = a[i] - borrow;
    int db = (i < m ? b[i] : 0);

    if (da < db) {
      da += 10;
      borrow = 1;
    } else {
      borrow = 0;
    }

    res[i] = da - db;
  }

  return res;
}

vint add(const vint &a, const vint &b) {
  int n = a.size();
  int m = b.size();
  int maxLen = max(n, m);

  vint res;
  res.reserve(maxLen + 1);

  int carry = 0;

  for (int i = 0; i < maxLen; i++) {
    int da = (i < n ? a[i] : 0);
    int db = (i < m ? b[i] : 0);

    int sum = da + db + carry;
    res.push_back(sum % 10);
    carry = sum / 10;
  }

  if (carry)
    res.push_back(carry);

  return res;
}

real operator-(const real &x, const real &y);
real operator+(const real &x, const real &y) {
  if (x.sign * y.sign == NEG) {
    return x - (-y);
  }

  SIGN sign = x.sign;

  vint xv = x.vec, yv = y.vec;
  if (xv.size() < yv.size()) {
    reverse(all(xv));
    xv.resize(yv.size(), 0);
    reverse(all(xv));
  }
  if (xv.size() > yv.size()) {
    reverse(all(yv));
    yv.resize(xv.size(), 0);
    reverse(all(yv));
  }

  vint plus = add(xv, yv);

  real res(plus, sign);
  normalize(res);

  return res;
}

real operator-(const real &x, const real &y) {
  if (x.sign * y.sign == NEG) {
    return x + (-y);
  }

  real a = x, b = y;

  bool swaped = false;
  SIGN sign = x.sign;
  if (a < b) {
    swaped = true;
    swap(a, b);
  }

  // so now a > b
  vint av = a.vec, bv = b.vec;
  if (av.size() < bv.size()) {
    reverse(all(av));
    av.resize(bv.size(), 0);
    reverse(all(av));
  }
  if (av.size() > bv.size()) {
    reverse(all(bv));
    bv.resize(av.size(), 0);
    reverse(all(bv));
  }

  vint sub = subtract(av, bv);

  real res(sub, sign);
  if (swaped)
    res.sign = -res.sign;

  return res;
}

// we suppose xv < 1 so it can be written as real
real operator*(const real &x, vint &v) {
  int K = x.vec.size();

  real ZERO({0});
  vint ZEROv{0};

  vint vx = x.vec;
  while (!vx.empty() and vx.back() == 0)
    vx.pop_back();
  if (vx.empty())
    return ZERO;

  vint vv = v;
  vv = trim(vv);
  if (vv == ZEROv)
    return ZERO;

  vint mul = fastmul(vv, vx);

  if (mul.size() > K)
    exit(0);

  vint resv(K, 0);
  for (int i = 0; i < mul.size(); i++) {
    resv[i] = mul[i];
  }

  return {resv};
}

bool operator<(const vint &a, const vint &b) {
  vint aa = a, bb = b;
  if (aa.size() < bb.size()) {
    aa.resize(bb.size(), 0);
  } else if (aa.size() > bb.size()) {
    bb.resize(aa.size(), 0);
  }

  for (int i = aa.size() - 1; i >= 0; i--) {
    if (aa[i] < bb[i])
      return true;
    if (aa[i] > bb[i])
      return false;
  }
  return false;
}
bool operator>(const vint &a, const vint &b) { return b < a; }
bool operator>=(const vint &a, const vint &b) { return !(a < b); }
bool operator<=(const vint &a, const vint &b) { return !(a > b); }
bool operator==(const vint &a, const vint &b) { return a >= b && a <= b; }

///////////////////////////////////////////////
////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
///////////////////////////////////////////////
/////////////////////////////////////////////////////////////

vint Av;
vint Bv;

const int P_MULT = 4;
const int ITERATIONS = 50;

void prepare() {
  string As, Bs;
  cin >> As >> Bs;

  PRECISION = P_MULT * As.length();

  for (char c : As) {
    Av.push_back(c - '0');
  }
  reverse(all(Av));
  for (char c : Bs) {
    Bv.push_back(c - '0');
  }
  reverse(all(Bv));
}

real get_Binverse() {
  int K = Bv.size();
  vint xv = {1};
  xv.resize(K);

  real x(xv);

  real a, b, c;
  for (int it = 0; it < ITERATIONS; it++) {
    a = x + x;
    b = x * x;
    c = b * Bv;
    x = a - c;
  }
  return x;
}

vint long_division() {
  vint floor;

  int rem = 0;
  int B = 0;
  for (int i = Bv.size() - 1; i >= 0; --i) {
    B *= 10;
    B += Bv[i];
  }

  for (int i = Av.size() - 1; i >= 0; --i) {
    rem *= 10;
    rem += Av[i];
    int t = rem / B;
    floor.push_back(t);
    rem -= t * B;
  }

  reverse(all(floor));
  floor = trim(floor);
  reverse(all(floor));
  return floor;
}

vint correct(const vint &v) {
  int MAX_ITERATIONS = 10;
  int counter = 0;

  vint vv = v;
  vint ans = fastmul(vv, Bv);

  while (Av < ans && counter < MAX_ITERATIONS) {
    ans = subtract(ans, Bv);
    vv = subtract(vv, {1});
    counter++;
    // if(counter == MAX_ITERATIONS) throw "";
  }
  do {
    ans = add(ans, Bv);
    vv = add(vv, {1});
    counter++;
    // if(counter == MAX_ITERATIONS) throw "";
  } while (Av >= ans && counter < MAX_ITERATIONS);
  vv = subtract(vv, {1});

  return vv;
}

void solve() {
  prepare();

  // cuz of the precision
  if (Bv.size() == 1) {
    vint res = long_division();

    reverse(all(res));
    res = correct(res);
    reverse(all(res));

    for (int i : res) {
      cout << i;
    }
    cout << endl;
    return;
  }

  real Binverse = get_Binverse();

  normalize(Binverse);

  int K = Binverse.vec.size();
  vint Binv = Binverse.vec;

  vint mul = fastmul(Av, Binv);

  if (mul.size() < K)
    mul = {0};
  else
    mul = {mul.begin() + K, mul.end()};

  mul = trim(mul);

  mul = correct(mul);

  reverse(all(mul));
  for (int d : mul)
    cout << d;
  cout << endl;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  solve();
}

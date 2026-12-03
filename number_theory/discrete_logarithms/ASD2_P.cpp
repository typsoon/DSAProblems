#include <bits/stdc++.h>
#include <cstdint>
#include <iostream>
#define int128 __int128

using namespace std;

int z;

int64_t my_sqrt(int128 a) {
  int128 l = 0, p = a;
  while (l != p) {
    auto s = (l + p) / 2;
    if (s * s < a) {
      l = s + 1;
    } else {
      p = s;
    }
  }
  return l;
}

int64_t fast_power_mod_p(int128 a, int128 pow, int128 p) {
  int128 apow = a;
  int128 x = 1;

  while (pow) {
    x *= (pow % 2) ? apow : 1;
    x %= p;

    apow = (apow * apow) % p;
    pow /= 2;
  }
  return x;
}

int64_t inverse(int128 a, int128 p) { return fast_power_mod_p(a, p - 2, p); }

int128 discrete_logarithm(int128 a, int128 b, int128 p) {
  if ((a % p == 0)) {
    return b == 0 ? 0 : -1;
  }

  auto u = my_sqrt(p);

  map<int128, int128> residue_to_val;
  int128 res = 1;

  for (int i = 0; i < u; i++) {
    residue_to_val.try_emplace(res, i);
    res = (res * a) % p;
  }

  int128 a_to_u_inv = inverse(res, p);

  res = 1;
  for (int i = 0; i < u; i++) {
    auto found = residue_to_val.find((res * b) % p);
    if (found != residue_to_val.end()) {
      return i * u + found->second;
    }
    res = (a_to_u_inv * res) % p;
  }

  return -1;
}

int main(int argc, char *argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;
  while (z--) {
    int64_t a, b, p;
    cin >> a >> b >> p;

    int64_t res = discrete_logarithm(a, b, p);

    cout << res << '\n';
  }
  return 0;
}

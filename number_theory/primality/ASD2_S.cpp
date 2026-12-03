#include <bits/stdc++.h>
#include <ios>
using namespace std;

typedef __int128 int128;

int z;

int128 gets(int128 val) {
  if (val == 0) {
    return numeric_limits<int128>::infinity();
  }

  int128 s = 0;
  while (val % 2 == 0) {
    s++;
    val /= 2;
  }
  return s;
}

int128 a_vals[] = {2,  3,  5,  7,  11, 13, 17, 19, 23, 29,
                   31, 37, 41, 43, 47, 53, 59, 61, 67, 71};

int128 fast_pow_mod_p(int128 a, int128 pow, int128 p) {
  int128 apow = a;
  int128 x = 1;

  while (pow) {
    x *= pow % 2 ? apow : 1;
    x %= p;

    apow = (apow * apow) % p;
    pow /= 2;
  }
  return x;
}

// 1 if it is prime
bool primality_test(int128 val) {
  if (val % 2 == 0) {
    return val == 2;
  }
  if (val == 1) {
    return false;
  }

  auto s = gets(val - 1);
  auto d = (val - 1) >> s;

  for (auto a : a_vals) {
    auto apow = fast_pow_mod_p(a, d, val);

    if (apow == 1) {
      continue;
    }
    if (apow == 0) {
      return a == val;
    }

    bool is_composite_guess = true;
    for (int i = 0; i < s; i++) {
      if (apow == val - 1) {
        is_composite_guess = false;
        break;
      }
      apow = (apow * apow) % val;
    }

    if (is_composite_guess) {
      return false;
    }
  }

  return true;
}

int main() {
  cin >> z;

  while (z--) {
    int64_t n;

    cin >> n;
    cout << (primality_test(n) ? "TAK" : "NIE") << '\n';
  }

  return 0;
}

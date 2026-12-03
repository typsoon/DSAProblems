#include <algorithm>
#include <bits/stdc++.h>
#include <vector>

using namespace std;

int z;

template <typename T> struct fft {
  /**
   * @brief cyclic group elements
   * */
  /**
   * @brief w = cyclic group elements
   * */
  fft(vector<T> w) : w(w) {}

  vector<T> operator()(const vector<T> &a, const vector<T> &b) {
    auto new_a = a, new_b = b;
    new_a.resize(w.size(), 0);
    new_b.resize(w.size(), 0);

    auto a_vals = inner_fft(new_a);
    auto b_vals = inner_fft(new_b);

    auto multiplied = a_vals;
    for (size_t i = 0; i < multiplied.size(); i++) {
      multiplied[i] *= b_vals[i];
    }

    reverse(w.begin() + 1, w.end());

    auto rev = inner_fft(multiplied);
    auto n = static_cast<T>(w.size());
    for_each(rev.begin(), rev.end(), [&n](auto &el) { el /= n; });

    reverse(w.begin() + 1, w.end());

    return rev;
  }

private:
  vector<T> w;

  vector<T> inner_fft(const vector<T> &a) {
    if (a.size() == 1) {
      return a;
    }

    vector<T> even(a.size() / 2), odd(a.size() / 2);
    for (size_t i = 0; i < even.size(); i++) {
      even[i] = a[2 * i];
      odd[i] = a[2 * i + 1];
    }

    auto even_vals = inner_fft(even);
    auto odd_vals = inner_fft(odd);

    return merge_polynomials(even_vals, odd_vals);
  }

  vector<T> merge_polynomials(const vector<T> &even, const vector<T> &odd) {
    auto n = even.size();
    vector<T> answer(n << 1);
    auto step_size = w.size() / (2 * n);

    for (size_t i = 0; i < n; i++) {
      answer[i] = even[i] + w[i * step_size] * odd[i];
      answer[i + n] = even[i] - w[i * step_size] * odd[i];
    }
    return answer;
  }
};

const int next_pow_of_2(const int size) {
  return size != 0 ? 1 << (__lg(size - 1) + 1) : 0;
}

int main() {
  cin >> z;
  while (z--) {
    string a, b;

    cin >> a >> b;
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    bool is_neg = 0;
    if (a.back() == '-') {
      a.pop_back();
      is_neg ^= 1;
    }
    if (b.back() == '-') {
      b.pop_back();
      is_neg ^= 1;
    }

    for_each(a.begin(), a.end(), [](auto &&val) { val -= '0'; });
    for_each(b.begin(), b.end(), [](auto &&val) { val -= '0'; });

    int n = next_pow_of_2(a.size() + b.size());

    typedef complex<double> cyc_gr_t;

    vector<cyc_gr_t> cyclic_group(n);
    auto div = cyc_gr_t(cyclic_group.size(), 0);
    // iota(cyclic_group.begin(), cyclic_group.end(), 0);
    // generate(cyclic_group.begin(), cyclic_group.end(),
    //          [div](auto &el) { return el * M_PI * 2i / div; });

    // cerr << n << '\n';
    for (size_t i = 0; i < cyclic_group.size(); i++) {
      double i_dbl = i;
      cyclic_group[i] = exp(i_dbl * M_PI * 2i / div);
    }

    vector<cyc_gr_t> a_casted(n), b_casted(n);

    transform(a.begin(), a.end(), a_casted.begin(),
              [](auto &el) { return cyc_gr_t(el, 0); });
    transform(b.begin(), b.end(), b_casted.begin(),
              [](auto &el) { return cyc_gr_t(el, 0); });

    // for (size_t i = 0; i < a.size(); i++) {
    //   a_casted[i] = cyc_gr_t(a[i], 0);
    // }
    // for (size_t i = 0; i < b.size(); i++) {
    //   b_casted[i] = cyc_gr_t(b[i], 0);
    // }

    auto fft_obj = fft(cyclic_group);
    auto res = fft_obj(a_casted, b_casted);

    vector<int> answer(res.size());
    transform(res.begin(), res.end(), answer.begin(),
              [](auto &el) { return static_cast<int>(el.real() + 0.5); });

    while (answer.size() > 1 && answer.back() == 0) {
      answer.pop_back();
    }
    bool is_nonzero = answer.back() != 0;
    reverse(answer.begin(), answer.end());

    cout << ((is_neg & is_nonzero) ? "-" : "");
    for (auto &&el : answer) {
      cout << el;
      // cout << el << ' ';
    }
    cout << '\n';
  }
  return 0;
}

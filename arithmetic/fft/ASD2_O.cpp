#include <bits/stdc++.h>
#include <cassert>
#include <cstdio>
#include <pthread.h>
#include <sys/types.h>

using namespace std;

template <typename T> struct fft {
  /**
   * @brief w = cyclic group elements
   * */
  fft(vector<T> &&w) : w(w) {
    auto n = w.size();
    assert((n & (n - 1)) == 0);
  }

  vector<T> operator()(const vector<T> &a, const vector<T> &b) {
    auto new_a = a, new_b = b;
    new_a.resize(w.size(), 0);
    new_b.resize(w.size(), 0);

    auto a_vals = inner_fft(new_a, 0, new_a.size());
    new_a.clear();
    auto b_vals = inner_fft(new_b, 0, new_b.size());
    new_b.clear();

    vector<T> multiplied = std::move(a_vals);
    for (size_t i = 0; i < multiplied.size(); i++) {
      multiplied[i] *= b_vals[i];
    }
    b_vals.clear();

    reverse(w.begin() + 1, w.end());

    auto rev = inner_fft(multiplied, 0, multiplied.size());
    auto n = static_cast<T>(w.size());
    for_each(rev.begin(), rev.end(), [&n](auto &el) { el /= n; });

    reverse(w.begin() + 1, w.end());

    return rev;
  }

private:
  vector<T> w;

  vector<T> inner_fft(const vector<T> &a, int start, int elements_count) {
    if (elements_count == 1) {
      return {a[start]};
    }

    auto even_vals = inner_fft(a, start, elements_count >> 1);

    auto step_size = a.size() / elements_count;
    auto odd_vals = inner_fft(a, start + step_size, elements_count >> 1);

    return merge_polynomials(std::move(even_vals), std::move(odd_vals));
  }

  vector<T> merge_polynomials(const vector<T> &&even, const vector<T> &&odd) {
    auto n = even.size();
    vector<T> answer(2 * n);
    auto step_size = w.size() / (2 * n);

    for (size_t i = 0; i < n; i++) {
      answer[i] = even[i] + w[i * step_size] * odd[i];
      answer[i + n] = even[i] - w[i * step_size] * odd[i];
    }
    return answer;
  }
};

const uint next_pow_of_2(const uint size) {
  return size != 0 ? 2 << __lg(size - 1) : 0;
}

typedef complex<double> cyc_gr_t;
vector<cyc_gr_t> get_cyclic_group(uint n) {
  vector<cyc_gr_t> cyclic_group(n);
  auto pi = acos(-1);
  auto step = (2 * pi / n) * 1i;
  for (uint i = 0; i < n; i++) {
    double i_dbl = i;
    cyclic_group[i] = exp(i_dbl * step);
  }
  return cyclic_group;
}

int z;

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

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

    vector<cyc_gr_t> a_casted(a.size()), b_casted(b.size());
    auto sub0andcast = [](char &el) { return static_cast<cyc_gr_t>(el - '0'); };
    transform(a.begin(), a.end(), a_casted.begin(), sub0andcast);
    transform(b.begin(), b.end(), b_casted.begin(), sub0andcast);

    a.clear();
    b.clear();

    auto n = next_pow_of_2(a_casted.size() + b_casted.size());
    auto fft_obj = fft(get_cyclic_group(n));
    auto res = fft_obj(a_casted, b_casted);

    a_casted.clear();
    b_casted.clear();

    vector<int> answer(res.size());
    transform(res.begin(), res.end(), answer.begin(),
              [](auto &el) { return round(el.real()); });

    while (!answer.empty() && answer.back() == 0) {
      answer.pop_back();
    }
    if (answer.empty()) {
      cout << "0\n";
      continue;
    }

    cout << (is_neg ? "-" : "");

    int in_memory = 0;

    for (auto &el : answer) {
      auto temp = el + in_memory;
      el = temp % 10;
      in_memory = temp / 10;
    }
    while (in_memory) {
      answer.push_back(in_memory % 10);
      in_memory /= 10;
    }

    reverse(answer.begin(), answer.end());
    for (auto &el : answer) {
      cout << el;
    }

    cout << '\n';
  }
  return 0;
}

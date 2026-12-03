#include <bits/stdc++.h>
#include <vector>

using namespace std;

using num_t = long double;

template <typename T> num_t kahan(const vector<T> &nums) {
  T sum = 0;
  T c = 0;

  for (auto &val : nums) {
    const auto v = val + c;
    const auto next_sum = sum + v;
    c = v - (next_sum - sum);
    sum = next_sum;
  }

  return sum;
}

int main(int argc, char *argv[]) {
  int n;

  cin >> n;

  string str;

  vector<num_t> nums(n);

  for (int i = 0; i < n; i++) {
    cin >> str;

    nums[i] = stold(str);
  }

  auto ans = kahan(nums);

  std::cout.precision(11);
  std::cout.setf(std::ios::fixed, std::ios::floatfield);
  cout << ans << '\n';

  return 0;
}

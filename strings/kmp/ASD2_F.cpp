#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
#include <vector>

using namespace std;

vector<int> get_pi(const string &word) {
  vector<int> pi(word.size() + 1);
  int t = pi[0] = -1;

  for (size_t i = 0; i < word.length(); i++) {
    while (t != -1 && word[t] != word[i]) {
      t = pi[t];
    }
    pi[i + 1] = ++t;
  }

  return pi;
}

int z;
int main(int argc, char *argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;

  while (z--) {
    int n;
    cin >> n;
    string word;
    cin >> word;

    auto pi = get_pi(word);

    vector<pair<int, int>> answers;
    for (size_t i = 1; i < pi.size(); i++) {
      unsigned int period = i - pi[i];

      if (period != i && (i % period) == 0) {
        answers.push_back({i, i / period});
      }
    }

    cout << answers.size() << '\n';
    for (auto [a, b] : answers) {
      cout << a << ' ' << b << '\n';
    }
  }
  return 0;
}

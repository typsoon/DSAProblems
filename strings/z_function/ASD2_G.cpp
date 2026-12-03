#include <algorithm>
#include <bits/stdc++.h>
#include <ios>
#include <iostream>
#include <vector>

using namespace std;

int z;

vector<int> get_z(const string &word) {
  vector<int> z(word.size() + 1, 0);

  for (int i = 1, pref_len = 0, k; i <= (int)word.size();
       i += k, pref_len = max(pref_len - k, 0)) {
    while (i + pref_len < (int)word.size() &&
           word[pref_len] == word[i + pref_len]) {
      pref_len++;
    }

    z[i] = pref_len;
    for (k = 1; k < pref_len && k + z[k] < pref_len; k++) {
      z[i + k] = z[k];
    }
  }
  return z;
}

vector<int> get_spref(const vector<int> &table) {
  vector<int> answer(table.size() + 1, 0);
  for (int i = 1; i < answer.size(); i++) {
    answer[i] = answer[i - 1] + table[i - 1];
  }
  return answer;
}

int main(int argc, char *argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  cin >> z;
  while (z--) {
    int n;
    string mantra, word;

    cin >> n >> mantra;
    cin >> n >> word;

    string temp_word = mantra + "#" + word + "/" + mantra;
    auto z = get_z(temp_word);

    reverse(temp_word.begin(), temp_word.end());
    auto rev_z = get_z(temp_word);
    reverse(temp_word.begin(), temp_word.end());
    reverse(rev_z.begin(), rev_z.end());

    vector<bool> is_answer(word.size(), false);
    vector<int> spref(word.size(), 0);

    for (int i = mantra.length() + 1; temp_word[i] != '/'; i++) {
      int val = z[i] + rev_z[i];
      if (val >= mantra.size()) {
        int temp = i - rev_z[i] - mantra.length() - 1;
        // cerr << z[i] << ' ' << rev_z[i] << "   ";
        // cerr << i - mantra.length() - 1 << ' ' << temp << ' ';
        spref.at(temp) += 1;

        temp += val - mantra.length() + 1;
        if (temp < spref.size()) {
          spref.at(temp) -= 1;
        }
        // cerr << temp << '\n';
      }
    }

    spref = get_spref(spref);

    vector<int> answer;
    for (int i = 1; i < spref.size(); i++) {
      if (spref[i] > 0) {
        answer.push_back(i - 1);
      }
    }

    cout << answer.size() << ' ';
    for (auto el : answer) {
      cout << el << ' ';
    }
    cout << '\n';
  }
  return 0;
}

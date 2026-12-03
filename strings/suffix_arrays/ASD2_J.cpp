#include <algorithm>
#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
#include <iostream>
#include <sched.h>
#include <vector>

using namespace std;

int z;

typedef vector<vector<int>> kmrs_type;
// typedef vector<array<int, 2>> radix_sorted_type;
typedef vector<pair<array<int, 2>, size_t>> radix_sorted_type;

void radix_sort(radix_sorted_type &data, int phases_left = 2) {}

kmrs_type get_kmrs(const vector<int> &first_kmr) {
  kmrs_type answer;
  answer.emplace_back(first_kmr);

  for (size_t i = 1; i < first_kmr.size(); i <<= 1) {
    radix_sorted_type to_radix_sort;
    auto &act_kmr = answer.back();

    to_radix_sort.push_back({{INT_MIN, INT_MIN}, 0});
    for (size_t j = 1; j < first_kmr.size(); j++) {
      to_radix_sort.push_back({
          {
              act_kmr[j],
              j + i < act_kmr.size() ? act_kmr[j + i] : INT_MIN,
          },
          j,
      });
    }
    // TODO: make this a radix_sort
    sort(to_radix_sort.begin(), to_radix_sort.end());

    answer.emplace_back(first_kmr.size());
    int distinct_cnt = 0;
    for (size_t j = 1; j < to_radix_sort.size(); j++) {
      // answer.back().at(to_radix_sort[j][0]) = j;
      if (to_radix_sort[j - 1].first != to_radix_sort[j].first) {
        distinct_cnt++;
      }

      answer.back().at(to_radix_sort[j].second) = distinct_cnt;
    }
  }

  return answer;
}

vector<int> get_rank_table(vector<int> &first_kmr) {
  return get_kmrs(first_kmr).back();
}

vector<int> get_suf_table(const vector<int> &rank_table) {
  vector<int> suf_table(rank_table.size());
  for (size_t i = 1; i < suf_table.size(); i++) {
    suf_table[rank_table[i]] = i;
  }
  return suf_table;
}

vector<int> get_lcpr(const vector<int> &data, const vector<int> &rank_table) {
  auto suf_table = get_suf_table(rank_table);

  vector<int> lcpr(rank_table.size());
  lcpr[0] = 0;
  for (size_t i = 1; i < lcpr.size(); i++) {
    auto prev_suf_pos = suf_table[rank_table[i] - 1];
    size_t j = max(lcpr[i - 1] - 1, 0);

    // Data is indexed from 0
    auto tmp_i = i - 1;
    prev_suf_pos--;
    while (prev_suf_pos + j < data.size() && tmp_i + j < data.size() &&
           data[prev_suf_pos + j] == data[tmp_i + j]) {
      j++;
    }

    lcpr[i] = j;
  }

  return lcpr;
}

int main(int argc, char *argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;
  while (z--) {
    int n;
    cin >> n;

    vector<int> numbers(n);
    for (auto &&num : numbers) {
      char temp;
      cin >> temp;
      num = temp;
    }

    set<int> distinct;
    for (size_t i = 0; i < numbers.size(); i++) {
      distinct.insert(numbers[i]);
    }

    map<int, int> how_many_leq;
    int i = 1;
    for (auto el : distinct) {
      how_many_leq[el] = i++;
    }
    for (size_t i = 0; i < numbers.size(); i++) {
      numbers[i] = how_many_leq[numbers[i]];
    }

    // kmrs are idexed from 1
    vector<int> first_kmr(numbers.size() + 1, 0);
    copy(numbers.begin(), numbers.end(), first_kmr.begin() + 1);

    auto rank_table = get_rank_table(first_kmr);
    auto suf_table = get_suf_table(rank_table);
    auto lcpr = get_lcpr(numbers, rank_table);

    for (size_t i = 1; i < lcpr.size(); i++) {
      size_t next_rank = rank_table[i] + 1;
      auto next_comm =
          (next_rank < suf_table.size()) ? lcpr[suf_table[next_rank]] : 0;

      cout << max(lcpr[i], next_comm) << ' ';
    }
    cout << '\n';
  }

  return 0;
}

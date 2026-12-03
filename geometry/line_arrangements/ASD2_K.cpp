#include <algorithm>
#include <bits/stdc++.h>
#include <cstddef>
#include <cstdint>
#include <ios>
#include <iostream>
#include <vector>

using namespace std;

#define int long long

struct point {
  int x, y;
};

struct river {
  int A, B, C;

  int substitute(const point &pt) const { return A * pt.x + B * pt.y + C; }
};

bool rivers_intersect(const river &a, const river &b) {
  bool are_parralel = a.B * b.A == b.B * a.A;
  return !are_parralel;
}

int z;

// Using the euler formula
int faces_cnt(const vector<river> &rivers) {
  int answer = 2;

  for (size_t i = 1; i < rivers.size(); i++) {
    int intersect_cnt = 0;
    for (size_t j = 0; j < i; j++) {
      intersect_cnt += rivers_intersect(rivers[i], rivers[j]);
    }

    answer += intersect_cnt + 1;
  }

  return answer;
}

int safe_faces(const vector<river> &rivers, const vector<point> &knights) {
  if (knights.empty()) {
    return 0;
  }
  vector<vector<bool>> inter_cnt(knights.size(), vector<bool>(rivers.size()));

  for (size_t i = 0; i < knights.size(); i++) {
    for (size_t river = 0; river < rivers.size(); river++) {
      inter_cnt[i][river] =
          rivers[river].substitute(knights[i]) < 0 ? false : true;
    }
  }
  sort(inter_cnt.begin(), inter_cnt.end());

  int answer = 1;
  for (size_t i = 1; i < knights.size(); i++) {
    answer += inter_cnt[i] != inter_cnt[i - 1];
  }

  return answer;
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;

  while (z--) {
    int rivers_cnt, knights_cnt;

    cin >> rivers_cnt >> knights_cnt;

    vector<river> rivers(rivers_cnt);
    vector<point> knights(knights_cnt);

    for (int i = 0; i < rivers_cnt; i++) {
      auto &riv = rivers[i];
      cin >> riv.A >> riv.B >> riv.C;
    }

    for (int i = 0; i < knights_cnt; i++) {
      auto &knight = knights[i];
      cin >> knight.x >> knight.y;
    }

    // cerr << faces_cnt(rivers) << '\n' << safe_faces(rivers, knights) << '\n';

    cout << ((faces_cnt(rivers) == safe_faces(rivers, knights)) ? "PROTECTED"
                                                                : "VULNERABLE")
         << '\n';
  }

  return 0;
}

#include <algorithm>
#include <bits/stdc++.h>
#include <cassert>

using namespace std;

int z;

template <typename val_t> struct image {
  vector<val_t> data;
  uint a, b;
  int cost;

  image(int a, int b, int cost) : data(a * b, 0), a(a), b(b), cost(cost) {}
};

template <typename val_t> istream &operator>>(istream &in, image<val_t> &im) {
  string combined;
  for (uint i = 0; i < im.a; i++) {
    string temp;
    cin >> temp;
    assert(temp.size() == im.b);
    combined += temp;
  }

  replace(combined.begin(), combined.end(), '.', (char)0);
  replace(combined.begin(), combined.end(), 'x', (char)1);
  copy(combined.begin(), combined.end(), im.data.begin());

  return in;
}

template <typename T> int get_answer(const vector<image<T>> &images_initial) {
  auto images = images_initial;
  int answer = 0;

  for (uint i = 0; i < images.size(); i++) {
    auto &im = images[i];
    auto first_one_pos =
        find(im.data.begin(), im.data.end(), 1) - im.data.begin();

    if ((uint)first_one_pos == im.data.size()) {
      continue;
    }

    for (uint row = i + 1; row < images.size(); row++) {
      if (images[row].data[first_one_pos]) {
        for (uint l = 0; l < images[row].data.size(); l++) {
          images[row].data[l] ^= images[i].data[l];
        }
      }
    }

    answer += im.cost;
  }

  return answer;
}

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> z;

  while (z--) {
    int n;
    uint a, b;
    cin >> n >> a >> b;

    vector<image<char>> images;
    for (int i = 0; i < n; i++) {
      int cost;
      cin >> cost;

      images.emplace_back(a, b, cost);
      cin >> images.back();
    }

    images.emplace_back(a, b, 0);
    sort(images.begin(), images.end(),
         [](auto &a, auto &b) { return a.cost < b.cost; });

    cout << get_answer(images) << '\n';
  }

  return 0;
}

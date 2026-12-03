#include <algorithm>
#include <bits/stdc++.h>
#include <cassert>

using namespace std;

int z;

template <typename val_t> struct image {
  valarray<val_t> data;
  uint a, b;
  int cost;

  image(int a, int b, int cost) : data(a * b), a(a), b(b), cost(cost) {}
};

string to_string(const image<char> &im) {
  string res;
  for (uint i = 0; i < im.data.size(); i++) {
    res.push_back(im.data[i] + '0');
  }
  return res;
}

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
  im.data = decltype(im.data)(combined.size());
  copy(combined.begin(), combined.end(), begin(im.data));

  return in;
}

template <typename T> struct base {
  vector<image<T>> images;
  vector<uint> im_order;
  size_t base_size() const { return images.size(); }

  void add_image(image<T> &&im) {
    images.emplace_back(std::move(im));
    auto im_copy = images;
    sort(im_order.begin(), im_order.end(), [&im_copy](auto &a, auto &b) {
      for (uint i = 0; i < im_copy[a].data.size(); i++) {
        if (im_copy[a].data[i] || im_copy[b].data[i]) {
          return im_copy[a].data[i] < im_copy[b].data[i];
        }
      }
      return true;
    });
  }

  bool try_add_image(const image<T> &im) {
    auto im_copy = im;
    auto &im_data = im_copy.data;

    if (base_size() == 0) {
      add_image(std::move(im_copy));
      return true;
    }

    bool was_zeroed;
    for (size_t col = 0; col < im.data.size(); col++) {
      if (im_data[col]) {
        was_zeroed = false;
        for (uint row = 0; row < base_size(); row++) {
          auto &temp = images[im_order[row]].data;

          if (temp[col]) {
            im_data = im_data ^ temp;
            was_zeroed = true;
            break;
          }
        }

        if (!was_zeroed) {
          add_image(std::move(im_copy));
          return true;
        }
      }
    }
    return false;
  }
};

template <typename T> base<T> get_base(const vector<image<T>> &images) {
  base<T> answer;

  for (auto &im : images) {
    answer.try_add_image(im);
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

    vector<int> indices(images.size());
    iota(indices.begin(), indices.end(), 0);
    sort(indices.begin(), indices.end(), [&images](auto &a, auto &b) {
      return images[a].cost < images[b].cost;
    });

    decltype(images) sorted;
    sorted.emplace_back(a, b, 0);
    for (auto &ind : indices) {
      sorted.push_back(images[ind]);
    }
    images.clear();

    auto best_base = get_base(sorted);
    int answer = 0;
    for (auto &el : best_base.images) {
      answer += el.cost;
    }

    cout << answer << '\n';
  }

  return 0;
}

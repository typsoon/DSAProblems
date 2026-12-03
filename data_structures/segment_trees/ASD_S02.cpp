#include <bits/stdc++.h>
#define int long long

using namespace std;

int z;

struct Value {
  int max_occ_places = 0;

  Value(int max_occ_places = 0) : max_occ_places(max_occ_places) {}
};

Value operator+(const Value &a, const Value &b) {
  return {max(a.max_occ_places, b.max_occ_places)};
}

struct Modifier {
  int mod = 0;

  Modifier(int mod = 0) : mod(mod) {}

  Value operator()(const Value &a) const {
    return Value(a.max_occ_places + mod);
  }

  Modifier operator*(const Modifier &a) const { return Modifier(mod + a.mod); }
};

struct Node {
  Value val = Value();
  Modifier mod = Modifier();

  operator Value() const { return mod(val); }
};

struct SegmentTree {
private:
  const int base;
  vector<Node> data;

  void push(size_t v);
  void pull(size_t v);

public:
  SegmentTree(int n) : base(1 << (__lg(n) + 1)), data(base * 2) {}
  Value query(size_t l, size_t r);
  void update(size_t l, size_t r, const Modifier &mod);
};

void SegmentTree::push(size_t v) {
  data[2 * v].mod = data[v].mod * data[2 * v].mod;
  data[2 * v + 1].mod = data[v].mod * data[2 * v + 1].mod;
  data[v].mod = Modifier();
}

void SegmentTree::pull(size_t v) {
  data[v].val = data[2 * v] + data[2 * v + 1];
}

Value SegmentTree::query(size_t left, size_t right) {
  left = base - 1 + left;
  right = base - 1 + right;

  Value left_val = data[left];
  Value right_val = data[right];

  if (right < left) {
    return Value();
  }

  if (left == right) {
    while (left) {
      left /= 2;
      left_val = data[left].mod(left_val);
    }

    return left_val;
  }

  while (left / 2 != right / 2) {
    if (left % 2 == 0) {
      left_val = left_val + data[left + 1];
    }

    if (right % 2 == 1) {
      right_val = data[right - 1] + right_val;
    }

    left /= 2;
    right /= 2;

    left_val = data[left].mod(left_val);
    right_val = data[right].mod(right_val);
  }

  auto answer = left_val + right_val;

  while (left) {
    left /= 2;
    answer = data[left].mod(answer);
  }

  return answer;
}

void SegmentTree::update(size_t left, size_t right, const Modifier &mod) {
  left = base - 1 + left;
  right = base - 1 + right;

  if (right < left) {
    return;
  }

  for (int pow_of_2 = base * 2; pow_of_2 >= 2; pow_of_2 /= 2) {
    push(left / pow_of_2);
    push(right / pow_of_2);
  }

  data[left].mod = mod * data[left].mod;
  if (left != right) {
    data[right].mod = mod * data[right].mod;
  }

  while (left / 2 != right / 2) {
    if (left % 2 == 0) {
      data[left + 1].mod = mod * data[left + 1].mod;
    }

    if (right % 2 == 1) {
      data[right - 1].mod = mod * data[right - 1].mod;
    }

    left /= 2;
    right /= 2;

    pull(left);
    pull(right);
  }

  while (left) {
    left /= 2;
    pull(left);
  }
}

int32_t main() {
  cin >> z;

  while (z--) {
    int n, m, q;

    cin >> n >> m >> q;
    n = max(n, 2ll);

    SegmentTree seg_tree(n);

    while (q--) {
      int l, r, people_num;

      cin >> l >> r >> people_num;

      r--;

      if (seg_tree.query(l, r).max_occ_places + people_num <= m) {
        cout << "T\n";
        seg_tree.update(l, r, Modifier(people_num));
      } else {
        cout << "N\n";
      }
    }
  }

  return 0;
}

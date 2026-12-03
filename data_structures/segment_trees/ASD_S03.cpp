#include <bits/stdc++.h>

using std::vector;

template <typename Value, typename Modifier> struct Node {
private:
  Value val;

public:
  Modifier mod = {};
  operator Value() const { return mod(val); }

  Node(const Value &value = {}) : val(value) {}
};

template <typename Value, typename Modifier> class SegmentTree {
  const std::size_t base;
  const std::size_t root = 1;
  vector<Node<Value, Modifier>> data;

  void push(std::size_t vertex);

  inline int get_base(int n) {
    if (n <= 1) {
      return 1;
    }

    return 1 << (std::__lg(n - 1) + 1);
  }

public:
  SegmentTree(std::size_t n, Value value = {});
  SegmentTree(const std::vector<Value> &values);
  Value query(std::size_t begin, std::size_t end) const;
  void update(std::size_t begin, std::size_t end, Modifier modifier);
};

template <typename Value, typename Modifier>
SegmentTree<Value, Modifier>::SegmentTree(std::size_t n, Value value)
    : base(get_base(n)), data(2 * base) {
  for (size_t i = 0; i < n; i++) {
    data[base + i] = value;
  }

  for (size_t i = base - 1; i > 0; i--) {
    data[i] = data[2 * i] + data[2 * i + 1];
  }
}

template <typename Value, typename Modifier>
SegmentTree<Value, Modifier>::SegmentTree(const vector<Value> &value)
    : base(get_base(value.size())), data(2 * base) {
  for (size_t i = 0; i < value.size(); i++) {
    data[base + i] = value[i];
  }

  for (size_t i = base - 1; i > 0; i--) {
    data[i] = data[2 * i] + data[2 * i + 1];
  }
}

template <typename Value, typename Modifier>
Value SegmentTree<Value, Modifier>::query(std::size_t begin,
                                          std::size_t end) const {
  if (end <= begin) {
    return {};
  }

  std::function<Value(size_t, size_t, size_t)> recQuery =
      [&](std::size_t vertex, std::size_t left, std::size_t right) -> Value {
    if (left >= right) {
      return Value();
    }

    if (right <= begin || left >= end) {
      return Value();
    }

    if (left >= begin && right <= end) {
      return data[vertex];
    }

    auto pivot = left + (right - left) / 2;

    return data[vertex].mod(recQuery(2 * vertex, left, pivot) +
                            recQuery(2 * vertex + 1, pivot, right));
  };

  return recQuery(root, 0, base);
}

using std::size_t;

template <typename Value, typename Modifier>
void SegmentTree<Value, Modifier>::push(size_t vertex) {
  data[2 * vertex].mod = data[vertex].mod * data[2 * vertex].mod;
  data[2 * vertex + 1].mod = data[vertex].mod * data[2 * vertex + 1].mod;
  data[vertex].mod = {};
}

template <typename Value, typename Modifier>
void SegmentTree<Value, Modifier>::update(std::size_t begin, std::size_t end,
                                          const Modifier modifier) {
  if (end <= begin) {
    return;
  }

  std::function<void(size_t, size_t, size_t)> recUpdate =
      [&](size_t vertex, size_t left, size_t right) {
        if (left >= right || right <= begin || left >= end) {
          return;
        }

        if (left >= begin && right <= end) {
          data[vertex].mod = modifier * data[vertex].mod;
          return;
        }

        auto pivot = left + (right - left) / 2;

        push(vertex);

        recUpdate(2 * vertex, left, pivot);
        recUpdate(2 * vertex + 1, pivot, right);

        data[vertex] = data[2 * vertex] + data[2 * vertex + 1];
      };

  recUpdate(root, 0, base);
}



#include <bits/stdc++.h>

struct MaxValue
{
    MaxValue(int v = 0) : value(v) {}

    friend MaxValue operator+(MaxValue l, MaxValue r)
    {
        return std::max(l.value, r.value);
    }

    friend std::ostream &operator<<(std::ostream &out, MaxValue v)
    {
        return out << v.value;
    }

    int value;
};

struct PlusModifier
{
    PlusModifier(int a = 0) : add(a) {}

    friend PlusModifier operator*(PlusModifier l, PlusModifier r)
    {
        return l.add + r.add;
    }

    MaxValue operator()(MaxValue v) const
    {
        return v.value + add;
    }

    int add;
};

template <class T>
void makeQueries(const T &tree)
{
    std::cout << tree.query(3, 3) << ' ';
    std::cout << tree.query(0, 2) << ' ';
    std::cout << tree.query(0, 3) << ' ';
    std::cout << tree.query(6, 10) << ' ';
    std::cout << tree.query(4, 6) << std::endl;
}

int main()
{
    SegmentTree<MaxValue, PlusModifier> tree(10);

    makeQueries(tree);

    tree.update(2, 5, 5);
    makeQueries(tree);

    auto treeCopy = tree;

    tree.update(4, 7, 3);
    makeQueries(tree);

    tree.update(4, 6, 10);
    makeQueries(tree);
    makeQueries(treeCopy);
}
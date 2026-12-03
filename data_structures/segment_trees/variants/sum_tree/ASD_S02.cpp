#include <bits/stdc++.h>
#define int long long

using namespace std;

int z;

struct Value
{
    int places = 0;
};

Value operator+(const Value &a, const Value &b)
{
    return {a.places + b.places};
}

struct Modifier
{
    int mod = 0;

    Modifier(int mod = 0) : mod(mod) {}

    Value operator()(const Value &a) const
    {
        return {a.places + mod};
    }

    Modifier operator*(const Modifier &a) const
    {
        return {mod + a.mod};
    }
};

struct Node
{
    Value val;
    Modifier mod;

    operator Value() const { return mod(val); }
};

struct SegmentTree
{
private:
    const int base;
    vector<Node> data;

    void push(size_t v);

public:
    SegmentTree(int n) : base(1 << (__lg(n) + 1)), data(base * 2) {}
    Value query(size_t l, size_t r) const;
    void update(size_t l, size_t r, const Modifier &mod);
};

void SegmentTree::push(size_t v)
{
    data[2 * v].mod = data[v].mod * data[2 * v].mod;
    data[2 * v + 1].mod = data[v].mod * data[2 * v + 1].mod;
    data[v].mod = {};
}

Value SegmentTree::query(size_t left, size_t right) const
{
    left = base - 1 + left;
    right = base - 1 + right;

    Value left_val = data[left];
    Value right_val = data[right];

    if (right < left)
    {
        return {};
    }
    else if (left == right)
    {
        return data[left];
    }

    while (left / 2 != right / 2)
    {
        if (left % 2 == 0)
        {
            left_val = left_val + data[left + 1];
        }

        if (right % 2 == 1)
        {
            right_val = data[right - 1] + right_val;
        }

        left /= 2;
        right /= 2;

        left_val = data[left].mod(left_val);
        right_val = data[right].mod(right_val);
    }

    return left_val + right_val;
}

void SegmentTree::update(size_t left, size_t right, const Modifier &mod)
{
    left = base - 1 + left;
    right = base - 1 + right;

    for (int pow_of_2 = base * 2; pow_of_2 > 1; pow_of_2 /= 2)
    {
        push(left / pow_of_2);
        push(right / pow_of_2);
    }

    data[left].mod = mod * data[left].mod;
    data[right].mod = mod * data[right].mod;

    while (left / 2 != right / 2)
    {
        if (left % 2 == 0)
        {
            data[left + 1].mod = mod * data[left + 1].mod;
        }

        if (right % 2 == 1)
        {
            data[right - 1].mod = mod * data[right - 1].mod;
        }

        left /= 2;
        right /= 2;
    }
    push(0);
}

int32_t main()
{
    cin >> z;

    while (z--)
    {
        int n, m, q;

        cin >> n >> m >> q;

        SegmentTree seg_tree(n);

        while (q--)
        {
            int l, r, people_num;

            cin >> l >> r >> people_num;

            if (seg_tree.query(l, r).places + people_num <= m)
            {
                cout << "T\n";
                seg_tree.update(l, r, Modifier(people_num));
            }
            else
            {
                cout << "N\n";
            }
        }
    }

    return 0;
}
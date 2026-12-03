#include <bits/stdc++.h>
#define int long long

using std::vector;

template <typename Value, typename Modifier>
struct Node
{
private:
    Value val;

public:
    Modifier mod = {};
    operator Value() const
    {
        return mod(val);
    }

    Node(const Value &value = {}) : val(value) {}
};

template <typename Value, typename Modifier>
class SegmentTree
{
    const std::size_t base;
    const std::size_t root = 1;
    vector<Node<Value, Modifier>> data;

    void push(std::size_t vertex);

    inline int get_base(int n)
    {
        if (n <= 1)
        {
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
SegmentTree<Value, Modifier>::SegmentTree(std::size_t n, Value value) : base(get_base(n)), data(2 * base)
{
    for (size_t i = 0; i < n; i++)
    {
        data[base + i] = value;
    }

    for (size_t i = base - 1; i > 0; i--)
    {
        data[i] = data[2 * i] + data[2 * i + 1];
    }
}

template <typename Value, typename Modifier>
SegmentTree<Value, Modifier>::SegmentTree(const vector<Value> &value) : base(get_base(value.size())), data(2 * base)
{
    for (size_t i = 0; i < value.size(); i++)
    {
        data[base + i] = value[i];
    }

    for (size_t i = base - 1; i > 0; i--)
    {
        data[i] = data[2 * i] + data[2 * i + 1];
    }
}

template <typename Value, typename Modifier>
Value SegmentTree<Value, Modifier>::query(std::size_t begin, std::size_t end) const
{
    if (end <= begin)
    {
        return {};
    }

    std::function<Value(size_t, size_t, size_t)> recQuery = [&](std::size_t vertex, std::size_t left, std::size_t right) -> Value
    {
        if (left >= right)
        {
            return Value();
        }

        if (right <= begin || left >= end)
        {
            return Value();
        }

        if (left >= begin && right <= end)
        {
            return data[vertex];
        }

        auto pivot = left + (right - left) / 2;

        return data[vertex].mod(
            recQuery(2 * vertex, left, pivot) +
            recQuery(2 * vertex + 1, pivot, right));
    };

    return recQuery(root, 0, base);
}

using std::size_t;

template <typename Value, typename Modifier>
void SegmentTree<Value, Modifier>::push(size_t vertex)
{
    data[2 * vertex].mod = data[vertex].mod * data[2 * vertex].mod;
    data[2 * vertex + 1].mod = data[vertex].mod * data[2 * vertex + 1].mod;
    data[vertex].mod = {};
}

template <typename Value, typename Modifier>
void SegmentTree<Value, Modifier>::update(std::size_t begin, std::size_t end, const Modifier modifier)
{
    if (end <= begin)
    {
        return;
    }

    std::function<void(size_t, size_t, size_t)> recUpdate = [&](size_t vertex, size_t left, size_t right)
    {
        if (left >= right ||
            right <= begin ||
            left >= end)
        {
            return;
        }

        if (left >= begin && right <= end)
        {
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

inline int sum_upto(int n)
{
    return n * (n + 1) / 2;
}

struct SetInfo
{
    int count;
    int ordinary_sum;
    int fancy_sum;

    SetInfo operator+(int inc) const
    {
        SetInfo ans = *this;
        ans.ordinary_sum += count * inc;
        ans.fancy_sum += sum_upto(count) * inc;

        return ans;
    }
};

SetInfo operator+(const SetInfo &a, const SetInfo &b)
{
    return {a.count + b.count, a.ordinary_sum + b.ordinary_sum, a.fancy_sum + b.fancy_sum};
}

class Value
{
    Value(const SetInfo &active, const SetInfo &inactive) : active(active), inactive(inactive) {}
    friend Value operator+(const Value &a, const Value &b);

public:
    SetInfo active = {0, 0, 0};
    SetInfo inactive = {0, 0, 0};

    const int get_active_fancy_sum() { return active.fancy_sum; }

    Value(int val) : active({1, val, val}) {}
    Value() {}
};

Value operator+(const Value &a, const Value &b)
{
    Value sum = {a.active + b.active,
                 a.inactive + b.inactive};

    sum.active.fancy_sum += a.active.count * b.active.ordinary_sum;
    sum.inactive.fancy_sum += a.inactive.count * b.inactive.ordinary_sum;

    return sum;
}

class Modifier
{
    friend Modifier operator*(const Modifier &a, const Modifier &b);

    /// @brief {active_increment, inactive_increment}
    int increment[2] = {0};

    // / @brief if turn on is true then increment has to be false
    /// @brief first apply turn on and then increment
    bool turn_on = false;

public:
    int active_incr() const { return increment[0]; }
    int inactive_incr() const { return increment[1]; }

    static const Modifier turn_on_mod()
    {
        Modifier mod;
        mod.turn_on = true;
        return mod;
    };

    Value operator()(const Value &val) const
    {
        Value ans = val;
        if (turn_on)
        {
            std::swap(ans.active, ans.inactive);
        }

        ans.active = ans.active + active_incr();
        ans.inactive = ans.inactive + inactive_incr();

        return ans;
    }

    Modifier() {}
    Modifier(int inc_active) : increment{inc_active, 0} {}
};

using std::swap;

// Modifier operator*(const Modifier &a, const Modifier &b)
// {
//     Modifier composed;
//     composed.turn_on = (a.turn_on != b.turn_on);

//     for (auto i : {a, b})
//     {
//         if (composed.turn_on != i.turn_on)
//         {
//             swap(i.increment[0], i.increment[1]);
//         }

//         composed.increment[0] += i.increment[0];
//         composed.increment[1] += i.increment[1];
//     }

//     return composed;
// }

Modifier operator*(const Modifier &a, const Modifier &b)
{
    Modifier composed = b;
    composed.turn_on = (a.turn_on != b.turn_on);

    if (a.turn_on)
    {
        swap(composed.increment[0], composed.increment[1]);
    }
    composed.increment[0] += a.increment[0];
    composed.increment[1] += a.increment[1];

    return composed;
}

using namespace std;

int z;

int32_t main()
{
    cin >> z;

    while (z--)
    {
        size_t n;

        cin >> n;
        vector<Value> values(n);

        for (size_t i = 0; i < n; i++)
        {
            int temp;
            cin >> temp;
            values[i] = Value(temp);
        }

        SegmentTree<Value, Modifier> seg_tree(values);

        int q;

        cin >> q;

        while (q--)
        {
            int query_type;

            cin >> query_type;

            int l, r;
            cin >> l >> r;

            switch (query_type)
            {
            case 1:
                seg_tree.update(l, r, Modifier::turn_on_mod());
                break;

            case 2:
                int x;
                cin >> x;

                seg_tree.update(l, r, Modifier(x));
                break;

            case 3:
                cout << seg_tree.query(l, r).get_active_fancy_sum() << '\n';

                break;
            default:
                break;
            }
        }
    }

    return 0;
}
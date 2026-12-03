#include <bits/stdc++.h>
#include <algorithm>
// #define int long long

class Permutation;

using namespace std;

#define FIRST_IND 0
#define PERM_SIZE 8

class Permutation
{
    typedef array<short, PERM_SIZE> perm_array;
    perm_array perm_table;

    friend Permutation operator+(const Permutation &a, const Permutation &b);
    friend istream &operator>>(istream &stream, Permutation &a);
    friend ostream &operator<<(ostream &stream, const Permutation &a);

    Permutation(const perm_array &perm_table) : perm_table(perm_table) {}

public:
    Permutation()
    {
        for (size_t i = 0; i < perm_table.size(); i++)
        {
            perm_table[i] = i;
        }
    }

    Permutation(const Permutation &other) : perm_table(other.perm_table) {}

    Permutation reverse() const
    {
        perm_array reversed;

        for (size_t i = FIRST_IND; i < perm_table.size(); i++)
        {
            reversed[perm_table[i]] = i;
        }

        return Permutation(reversed);
    }
};

Permutation operator+(const Permutation &a, const Permutation &b)
{
    Permutation::perm_array composed;
    const auto &a_perm = a.perm_table;
    const auto &b_perm = b.perm_table;

    for (size_t i = FIRST_IND; i < a.perm_table.size(); i++)
    {
        composed[i] = b_perm.at(a_perm.at(i));
    }

    return Permutation(composed);
}

istream &operator>>(istream &stream, Permutation &a)
{
    for (size_t pos_at_perm = FIRST_IND; pos_at_perm < a.perm_table.size(); pos_at_perm++)
    {
        stream >> a.perm_table[pos_at_perm];
        a.perm_table[pos_at_perm]--;
    }

    return stream;
}

ostream &operator<<(ostream &stream, const Permutation &a)
{
    for (auto &&i : a.perm_table)
    {
        cout << i + 1 << ' ';
    }

    return stream;
}

struct Edge
{
    const size_t to;
    const Permutation perm;

    Edge(const size_t &to, const Permutation &perm) : to(to), perm(perm) {}
};

// typedef vector<vector<Edge>> Graph;
typedef vector<vector<Edge>> Graph;

void DFS_make_eulerian(const size_t vertex,
                       const size_t parent,
                       vector<int> &first_pos_at_cycle,
                       vector<int> &last_pos_at_cycle,
                       vector<Permutation> &eulerian_cycle,
                       const Graph &graph)
{
    function<void(int, int)> dfs_rek = [&](const size_t vertex, const size_t parent)
    {
        first_pos_at_cycle[vertex] = eulerian_cycle.size() - 1;

        for (const auto &child : graph.at(vertex))
        {
            size_t child_num = child.to;

            if (child_num != parent)
            {
                eulerian_cycle.emplace_back(child.perm);

                dfs_rek(child_num, vertex);

                eulerian_cycle.emplace_back(child.perm.reverse());
            }
        }

        last_pos_at_cycle[vertex] = eulerian_cycle.size();
    };

    dfs_rek(vertex, parent);
}

typedef Permutation Value;

class SegmentTree
{
    const int base;
    vector<Value> data;

public:
    SegmentTree(const vector<Permutation> &eul_cycle) : base(1 << (__lg(eul_cycle.size() - 1) + 1)), data(2 * base, Permutation())
    {
        for (size_t i = 0; i < eul_cycle.size(); i++)
        {
            data[i + base] = eul_cycle[i];
        }

        for (int i = base - 1; i > 0; i--)
        {
            data[i] = data[2 * i] + data[2 * i + 1];
        }
    }

    Value query(size_t left, size_t right) const
    {
        left += base;
        right += base;

        if (right < left)
        {
            return {};
        }

        if (left == right)
        {
            return data[left];
        }

        Value left_val = data[left];
        Value right_val = data[right];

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
        }

        return left_val + right_val;
    }

    void update(size_t point, const Value &val)
    {
        point += base;
        data[point] = val;

        while (point)
        {
            point /= 2;
            data[point] = data[2 * point] + data[2 * point + 1];
        }
    }
};

int z;

int32_t main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> z;

    while (z--)
    {
        size_t n;
        cin >> n;

        Graph graph(n + 1);

        // vector<int> parent(n + 1);
        for (size_t to = 2; to <= n; to++)
        {
            size_t from;
            cin >> from;

            // parent[to] = from;

            Permutation act_perm;
            cin >> act_perm;

            // Maybe add move constructor
            graph[from].emplace_back(to, act_perm);
            graph[to].emplace_back(from, act_perm.reverse());
        }

        vector<int> first_pos_at_cycle(graph.size());
        vector<int> last_pos_at_cycle(graph.size());

        vector<Permutation> eulerian_cycle;

        DFS_make_eulerian(1, -15, first_pos_at_cycle, last_pos_at_cycle, eulerian_cycle, graph);

        SegmentTree seg_tree(eulerian_cycle);
        eulerian_cycle.clear();

        int q;
        cin >> q;

        while (q--)
        {
            int query_type;
            cin >> query_type;
            if (query_type == 1)
            {
                int child;
                cin >> child;

                Permutation act_perm;
                cin >> act_perm;

                int edge_pos = first_pos_at_cycle[child];
                seg_tree.update(edge_pos, act_perm);

                int rev_edge_pos = last_pos_at_cycle[child];
                seg_tree.update(rev_edge_pos, act_perm.reverse());
            }
            else if (query_type == 2)
            {
                int u, v;

                cin >> u >> v;

                u = first_pos_at_cycle[u];
                v = first_pos_at_cycle[v];

                if (u == v)
                {
                    cout << Permutation() << '\n';
                }
                else if (v < u)
                {
                    cout << seg_tree.query(v + 1, u).reverse() << '\n';
                }
                else
                {
                    cout << seg_tree.query(u + 1, v) << '\n';
                }
            }
        }
    }

    return 0;
}
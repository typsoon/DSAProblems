#include <bits/stdc++.h>

#define wires std::array<int, 8>
wires id_perm = {0, 1, 2, 3, 4, 5, 6, 7};

wires compose(wires &a, wires &b)
{
    wires result;
    for (int i = 0; i < 8; i++)
        result[i] = b[a[i]];
    return result;
}

wires inverse(wires &a)
{
    wires result;
    for (int i = 0; i < 8; i++)
    {
        result[a[i]] = i;
    }
    return result;
}

class Tree
{
    int n;
    std::vector<std::vector<std::pair<int, wires>>> tree;

public:
    std::vector<wires> eulers_tour;
    std::vector<std::pair<int, int>> nodes_positions;

    Tree(int n) : n(n), tree(n + 1), nodes_positions(n)
    {
    }

    void add_edge(int parent, int child, wires &perm)
    {
        tree[parent].emplace_back(child, perm);
        wires inv = inverse(perm);
        tree[child].emplace_back(parent, inv);
    }

    void dfs(int v, int parent, int &curr_idx)
    {
        nodes_positions[v].first = curr_idx - 1;
        for (auto w : tree[v])
        {
            int u = w.first;
            wires perm = w.second;
            if (u == parent)
                continue;

            eulers_tour.push_back({perm});
            curr_idx++;
            dfs(u, v, curr_idx);
            eulers_tour.push_back({inverse(perm)});
            curr_idx++;
        }
        nodes_positions[v].second = curr_idx;
    }
};

class SegmentedTree
{
private:
    int size = 0;
    std::vector<wires> T;

public:
    SegmentedTree() {}
    SegmentedTree(std::vector<wires> &v)
    {
        int n = v.size();
        size = 1 << std::__lg(n);
        if (size != n)
            size = size * 2;

        T.resize(2 * size, id_perm);
        for (int i = 0; i < n; i++)
        {
            T[i + size] = v[i];
        }

        for (int i = size - 1; i > 0; i--)
        {
            T[i] = compose(T[2 * i], T[2 * i + 1]);
        }
    }
    wires query(int p, int q)
    {
        wires resL, resR;
        p += size;
        q += size;
        if (q == p)
            return id_perm;
        if (q < p)
        {
            return query(q, p);
        }
        resL = T[p];
        resR = id_perm; // prem identycznościowa
                        // T[p]
        while (p / 2 != q / 2)
        {                   // nie spotkamy się w braciach
            if (p % 2 == 0) // resL = resL złożone z T[p+1]
            {
                resL = compose(resL, T[p + 1]);
            }
            if (q % 2 == 1) // resR = T[q-1] złożone z resR
            {
                resR = compose(T[q - 1], resR);
            }
            p /= 2;
            q /= 2;
            // uwzględnienie dodatkowych wartości na ścieżce T[p] i T[q]
        }
        // resL złóż resR
        wires res = compose(resL, resR);

        return res;
    }

    void update(int p, wires &perm)
    {
        p += size;
        T[p] = perm;

        while (p /= 2)
        {
            T[p] = compose(T[2 * p], T[2 * p + 1]);
            // uwzględnij mienie dodatkowych wartości na ścieżce do korzenia T[p]
        }
    }

    // void print()
    // {
    //     for (int i = 1; i < 2 * size; i++)
    //     {
    //         for (int j = 0; j < 8; j++)
    //         {
    //             std::cout << T[i][j] << " ";
    //         }

    //         std::cout << "\n";
    //     }
    // }
};

void work(SegmentedTree &ST, Tree &T)
{
    int x;
    std::cin >> x;
    wires answer;

    if (x == 1)
    {
        int v;
        std::cin >> v;
        v--;

        wires perm;
        for (int j = 0; j < 8; j++)
        {
            std::cin >> perm[j];
            perm[j]--;
        }

        ST.update(T.nodes_positions[v].first, perm);
        wires inv = inverse(perm);
        ST.update(T.nodes_positions[v].second, inv);
    }
    else if (x == 2)
    {
        int u, v;
        std::cin >> u >> v;
        u--;
        v--;

        int u_fi = T.nodes_positions[u].first;
        int v_fi = T.nodes_positions[v].first;

        if (u == v)
        {
            answer = id_perm;
        }
        else if (u_fi < v_fi)
        {
            answer = ST.query(u_fi + 1, v_fi + 1);
        }
        else
        {
            answer = ST.query(v_fi + 1, u_fi + 1);
            answer = inverse(answer);
        }

        for (auto el : answer)
        {
            std::cout << el + 1 << " ";
        }
        std::cout << "\n";
    }
}

int main()
{
    // std::ios_base::sync_with_stdio(0);
    // std::cin.tie(0);
    // std::cout.tie(0);
    int queries;
    std::cin >> queries;
    while (queries--)
    {
        int n, q;
        std::cin >> n;
        Tree T(n);

        for (int i = 1; i < n; i++)
        {
            int p;
            wires perm;
            std::cin >> p;
            p--;
            for (int j = 0; j < 8; j++)
            {
                std::cin >> perm[j];
                perm[j]--;
            }

            T.add_edge(p, i, perm);
        }

        int curr_idx = 0;
        T.dfs(0, -1, curr_idx);

        SegmentedTree ST(T.eulers_tour);
        // ST.print();

        std::cin >> q;

        while (q--)
        {
            work(ST, T);
        }
    }
    return 0;
}
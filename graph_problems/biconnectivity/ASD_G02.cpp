#include <bits/stdc++.h>

using namespace std;

int z;

class Graph
{
public:
    enum color : char;

private:
    vector<vector<int>> graph;

    static color get_other(const color &a, const color &b)
    {
        color ans = static_cast<color>((a + 1) % 3);

        if (ans == b)
        {
            ans = static_cast<color>((ans + 1) % 3);
        }

        return ans;
    }

    struct low_neig_and_par
    {
        vector<int> lowest_neighbour;
        vector<int> parent;
    };

    low_neig_and_par get_ln_and_par(const int root, const int head);

public:
    enum color : char
    {
        first = 0,
        second = 1,
        third = 2
    };

    vector<color> get_colouring();

    void add_edge(int a, int b)
    {
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    Graph(int n) : graph(n + 1) {}
};

using color = Graph::color;

#define unvisited -1
Graph::low_neig_and_par Graph::get_ln_and_par(const int root, const int head)
{
    vector<int> low(graph.size());

    vector<int> lowest_neighbour(graph.size(), head);
    vector<int> parent_ind(graph.size(), head);

    vector<int> pre_time(graph.size(), unvisited);
    pre_time[head] = INT_MAX;

    int root_branches = 0;
    function<bool(int, int)> is_point_of_articulation = [&](int vertex, int child)
    {
        return (vertex == root) ? (++root_branches > 1) : (low[child] >= pre_time[vertex]);
    };

    int time = 0;
    bool not_bicontigous = false;
    function<void(int, int)> DFS = [&](int vertex, const int parent)
    {
        if (pre_time[vertex] != unvisited || not_bicontigous)
        {
            return;
        }

        pre_time[vertex] = ++time;
        low[vertex] = pre_time[vertex];

        parent_ind[vertex] = parent;

        for (auto &&neig : graph[vertex])
        {
            if (pre_time[neig] == unvisited)
            {
                DFS(neig, vertex);

                low[vertex] = min(low[vertex], low[neig]);

                not_bicontigous |= is_point_of_articulation(vertex, neig);
            }
            else if (neig != parent)
            {
                if (pre_time[neig] < pre_time[vertex])
                {
                    low[vertex] = min(low[vertex], pre_time[neig]);

                    if (pre_time[neig] < pre_time[lowest_neighbour[vertex]])
                    {
                        lowest_neighbour[vertex] = neig;
                    }
                }
            }
        }
    };

    DFS(root, head);

    if (find(pre_time.begin() + 1, pre_time.end(), unvisited) != pre_time.end())
    {
        not_bicontigous = true;
    }

    if (not_bicontigous)
    {
        return {{}, {}};
    }
    else
    {
        return {lowest_neighbour, parent_ind};
    }
}

vector<color> Graph::get_colouring()
{
    const int root = 1, head = 0;

    // auto [lowest_neighbour, parent] = get_ln_and_par(root, head);
    auto ln_and_par = get_ln_and_par(root, head);

    if (ln_and_par.parent.empty())
    {
        return {};
    }
    else
    {
        vector<color> colouring(graph.size(), third);
        colouring[head] = third;

        vector<bool> visited(graph.size(), false);
        function<void(int)> DFS = [&](int vertex)
        {
            if (visited[vertex])
            {
                return;
            }
            visited[vertex] = true;
            colouring[vertex] = get_other(colouring[ln_and_par.parent[vertex]], colouring[ln_and_par.lowest_neighbour[vertex]]);

            for (auto &&i : graph[vertex])
            {
                DFS(i);
            }
        };

        DFS(root);

        return colouring;
    }
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> z;

    while (z--)
    {
        int n, m;

        cin >> n >> m;

        Graph graph(n);

        while (m--)
        {
            int a, b;
            cin >> a >> b;

            graph.add_edge(a, b);
        }

        auto colouring = graph.get_colouring();

        if (colouring.empty())
        {
            cout << "NIE\n";
        }
        else
        {
            cout << "TAK ";
            for (size_t i = 1; i < colouring.size(); i++)
            {
                cout << colouring[i] + 1 << ' ';
            }
            cout << '\n';
        }
    }

    return 0;
}
#include <bits/stdc++.h>

using namespace std;

int z;

class SATGraph
{
private:
    size_t v_count;
    vector<vector<int>> graph;

    vector<int> get_postorder();
    vector<vector<int>> get_reversed();

    vector<int> get_scc_assignment();

    inline int get_ind(int vertex)
    {
        return vertex < 0 ? -1 * vertex : vertex + v_count;
    }

    inline int map_to_other(size_t ind)
    {
        return ind <= v_count ? ind + v_count : ind - v_count;
    }

public:
    void add_constraint(int a, int b)
    {
        a = get_ind(a);
        b = get_ind(b);

        graph.at(map_to_other(a)).push_back(b);
        graph.at(map_to_other(b)).push_back(a);
    }

    vector<bool> solve();

    SATGraph(int n) : v_count(n), graph(2 * v_count + 1) {}
};

vector<int> SATGraph::get_postorder()
{
    vector<int> postorder;

    vector<bool> visited(graph.size(), false);

    function<void(int)> DFS = [&](int vertex)
    {
        if (visited.at(vertex))
        {
            return;
        }
        visited.at(vertex) = true;

        for (auto &&i : graph.at(vertex))
        {
            DFS(i);
        }

        postorder.push_back(vertex);
    };

    for (size_t i = 0; i < graph.size(); i++)
    {
        DFS(i);
    }

    return postorder;
}

vector<vector<int>> SATGraph::get_reversed()
{
    vector<vector<int>> rev(graph.size());

    for (size_t i = 0; i < graph.size(); i++)
    {
        for (auto &&neig : graph.at(i))
        {
            rev.at(neig).push_back(i);
        }
    }

    return rev;
}

#define unvisited -1
vector<int> SATGraph::get_scc_assignment()
{
    auto postorder = get_postorder();
    auto rev_graph = get_reversed();

    vector<int> scc(graph.size(), unvisited);

    int start = 0;
    function<void(int)> DFS = [&](int vertex)
    {
        if (scc.at(vertex) != unvisited)
        {
            return;
        }
        scc.at(vertex) = start;

        for (auto &&i : rev_graph.at(vertex))
        {
            DFS(i);
        }
    };

    for (int i = postorder.size() - 1; i >= 0; i--)
    {
        int v = postorder[i];
        if (scc.at(v) == unvisited)
        {
            DFS(v);
            start++;
        }
    }

    return scc;
}

vector<bool> SATGraph::solve()
{
    auto postorder = get_postorder();
    auto scc_assignment = get_scc_assignment();

    vector<bool> solution(v_count + 1, unvisited);
    for (size_t i = 1; i <= v_count; i++)
    {
        if (scc_assignment.at(i) == scc_assignment.at(i + v_count))
        {
            return {};
        }
        solution[i] = scc_assignment.at(i) < scc_assignment.at(i + v_count);
    }

    return solution;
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

        SATGraph sat_graph(n);

        while (m--)
        {
            int a, b;
            cin >> a >> b;

            sat_graph.add_constraint(a, b);
        }

        auto solution = sat_graph.solve();

        if (solution.empty())
        {
            cout << "NIE\n";
        }
        else
        {
            cout << "TAK\n";
            for (size_t i = 1; i < solution.size(); i++)
            {
                cout << solution[i] << ' ';
            }

            cout << '\n';
        }
    }

    return 0;
}
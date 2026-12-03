#include <bits/stdc++.h>
#include <cassert>

#define int long long

using namespace std;

int z;

struct Edge
{
    int to, len;
};

class Graph
{
    vector<vector<Edge>> graph;
    vector<pair<int, Edge>> edges;

    pair<vector<int>, bool> calc_potential();

    vector<int> dikstra(int start, const vector<int> &potentials) const;

public:
    void add_edge(int from, Edge e)
    {
        graph[from].push_back(e);
        edges.push_back({from, e});
    }

    vector<vector<int>> get_distances();

    Graph(int n) : graph(n) {}
};

pair<vector<int>, bool> Graph::calc_potential()
{
    vector<int> potentials(graph.size(), 0);

    size_t epochs = graph.size() + 1;
    bool did_relax = false;

    while (epochs--)
    {
        did_relax = false;
        for (auto &&[from, ed] : edges)
        {
            auto new_pot = potentials[from] + ed.len;
            if (new_pot < potentials[ed.to])
            {
                did_relax = true;
                potentials[ed.to] = new_pot;
            }
        }
    }

    // transform(potentials.begin(), potentials.end(), potentials.begin(), [](int val)
    //           { return -val; });

    return {potentials, did_relax};
};

vector<int> Graph::dikstra(int start, const vector<int> &potentials) const
{
    vector<int> distances(graph.size(), numeric_limits<int>::max());
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> to_evaluate;

    distances[start] = 0;
    to_evaluate.push({0, start});

    while (!to_evaluate.empty())
    {
        auto [dist_to_v, v] = to_evaluate.top();
        to_evaluate.pop();

        if (dist_to_v != distances[v])
        {
            continue;
        }

        for (const auto &ed : graph[v])
        {
            auto new_dist = dist_to_v + ed.len + potentials[v] - potentials[ed.to];
            // auto new_dist = dist_to_v + ed.len + potentials[ed.to] - potentials[v];
            if (new_dist < distances[ed.to])
            {
                distances[ed.to] = new_dist;
                to_evaluate.push({new_dist, ed.to});
            }
        }
    }

    for (size_t to = 0; to < distances.size(); to++)
    {
        distances[to] += potentials[to] - potentials[start];
        // distances[to] += potentials[start] - potentials[to];
    }

    return distances;
}

vector<vector<int>> Graph::get_distances()
{
    // vector<vector<int>> answer = vector<vector<int>>(graph.size(), vector<int>(graph.size()));
    vector<vector<int>> answer = vector<vector<int>>(graph.size());
    auto [potentials, has_neg_cycle] = calc_potential();
    assert(has_neg_cycle == false);

    for (size_t i = 0; i < graph.size(); i++)
    {
        answer[i] = dikstra(i, potentials);
    }

    return answer;
}

int32_t main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> z;

    while (z--)
    {
        unordered_map<string, int> map_to_ind;
        size_t n, m;

        cin >> n;
        vector<string> names(n);

        for (size_t i = 0; i < n; i++)
        {
            cin >> names[i];
            map_to_ind[names[i]] = map_to_ind.size();
        }

        Graph graph(n);

        cin >> m;

        while (m--)
        {
            string a, b;
            int dist;

            cin >> a >> b >> dist;

            int a_code = map_to_ind[a], b_code = map_to_ind[b];
            graph.add_edge(a_code, {b_code, dist});
        }

        auto solution = graph.get_distances();

#define printer_stream cout << setfill(' ') << setw(12) << right
#define small_printer cout << setfill(' ') << setw(12) << right
        small_printer << "";
        for (auto &&i : names)
        {
            printer_stream << i;
        }
        cout << '\n';

        for (size_t row_num = 0; row_num < n; row_num++)
        {
            small_printer << names.at(row_num);
            for (size_t col_num = 0; col_num < n; col_num++)
            {
                printer_stream << solution.at(row_num).at(col_num);
            }
            cout << '\n';
        }
    }

    return 0;
}

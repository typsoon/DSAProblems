#include <bits/stdc++.h>
#define int long long

using namespace std;

int z;

struct Edge
{
    int to;
    int ed_len;
    int a, t, l;

    int get_delay(int start) const
    {
        // return dist;

        if (a == 0 && t == 0 && l == 0)
        {
            return ed_len;
        }

        start %= t;

        if ((start - a + t) % t < l)
        {
            return ed_len;
        }

        if (start < a)
        {
            return (a - start) + ed_len;
        }

        return (t + a - start) + ed_len;
    }
};

#define unvisited numeric_limits<int>::max()

vector<int> dijkstra(const vector<vector<Edge>> &graph, int start)
{
    vector<int> dist(graph.size(), unvisited);
    dist[start] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, std::greater<>> not_evaluated;
    not_evaluated.push({0, start});

    while (!not_evaluated.empty())
    {
        // auto pr = not_evaluated.top();
        auto [dist_to_v, act_v] = not_evaluated.top();
        not_evaluated.pop();

        if (dist_to_v != dist[act_v])
        {
            continue;
        }

        for (const Edge &e : graph[act_v])
        {
            auto new_dist = dist_to_v + e.get_delay(dist_to_v);
            if (new_dist < dist[e.to])
            {
                dist[e.to] = new_dist;
                not_evaluated.push({new_dist, e.to});
            }
        }
    }

    return dist;
}

int32_t main()
{
    cin >> z;

    while (z--)
    {
        int n, m;

        cin >> n >> m;

        vector<vector<Edge>> graph(n + 1);

        while (m--)
        {
            int from;
            Edge e;
            cin >> from >> e.to >> e.ed_len >> e.t >> e.a >> e.l;

            graph[from].push_back(e);
        }

        auto dist = dijkstra(graph, 1);

        if (dist[n] == unvisited)
        {
            cout << "NIE\n";
        }
        else
        {
            cout << dist[n] << '\n';
        }
    }

    return 0;
}
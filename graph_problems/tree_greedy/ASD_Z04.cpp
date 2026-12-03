#include <bits/stdc++.h>

using namespace std;

typedef vector<vector<int>> graph;

int z;

pair<int, bool> &DFS(graph &my_graph, vector<pair<int, bool>> &dp, const vector<bool> &marked,
                     vector<bool> &visited, int vertex)
{
    // bool is_leaf = true;
    int children_one_free_count = 0;
    visited[vertex] = true;

    for (auto &&child : my_graph[vertex])
    {
        if (visited[child])
        {
            continue;
        }
        // is_leaf = false;
        auto &[count, has_one_free] = DFS(my_graph, dp, marked, visited, child);
        children_one_free_count += has_one_free;
        dp[vertex].first += count;
    }

    if (marked[vertex])
    {
        if (children_one_free_count >= 1)
        {
            dp[vertex].first++;
        }
        else
        {
            dp[vertex].second = true;
        }
    }
    else if (children_one_free_count >= 1)
    {
        if (children_one_free_count >= 2)
        {
            dp[vertex].first++;
        }
        else
        {
            dp[vertex].second = true;
        }
    }

    return dp[vertex];
}

int main()
{
    cin >> z;

    while (z--)
    {
        int n, m;

        cin >> n;

        graph my_graph(n + 1);
        vector<bool> visited(my_graph.size(), false);
        vector<bool> marked(my_graph.size(), false);

        vector<pair<int, bool>> dp(my_graph.size(), {0, false});

        for (int i = 0; i < n - 1; i++)
        {
            int a, b;
            cin >> a >> b;

            my_graph[a].push_back(b);
            my_graph[b].push_back(a);
        }

        cin >> m;
        for (int i = 0; i < m; i++)
        {
            int v;
            cin >> v;
            marked[v] = true;
        }

        DFS(my_graph, dp, marked, visited, 1);

        cout << dp[1].first << '\n';
    }

    return 0;
}
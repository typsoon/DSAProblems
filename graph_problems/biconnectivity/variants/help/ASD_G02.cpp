#include <bits/stdc++.h>

void dfs(int v, int parent, std::vector<std::vector<int>> &graph, std::vector<int> &order, std::vector<int> &preorder, std::vector<int> &low,
         std::vector<bool> &visited, bool &is_biconnected, int &time)
{
    visited[v] = true;
    order[v] = low[v] = time;
    preorder.push_back(v);
    time++;
    int children = 0;

    for (int u : graph[v])
    {
        if (u == parent)
            continue;
        if (!visited[u])
        {
            if (v == 0)
            {
                children++;
            }

            dfs(u, v, graph, order, preorder, low, visited, is_biconnected, time);

            low[v] = std::min(low[u], low[v]);

            if (low[u] >= order[v] && v)
            {
                is_biconnected = false;
            }
        }
        else
        {
            low[v] = std::min(low[v], order[u]);
        }
    }
    if (children > 1)
        is_biconnected = false;
}

bool is_biconnected(int n, std::vector<std::vector<int>> &graph, std::vector<int> &order, std::vector<int> &preorder, std::vector<int> &low, std::vector<bool> &visited)
{
    bool is_biconnected = true;
    int time = 0;

    dfs(0, -1, graph, order, preorder, low, visited, is_biconnected, time);

    return is_biconnected;
}

int get_third_color(int first, int second)
{
    for (int i = 1; i < 4; i++)
    {
        if (i != first && i != second)
        {
            return i;
        }
    }
    return 0;
}

void dfs_colors(int v, int parent, std::vector<std::vector<int>> &graph, std::vector<int> &order, std::vector<int> &preorder, std::vector<int> &low, std::vector<bool> &visited, std::vector<int> &colors)
{
    visited[v] = true;
    if (parent == -1)
    {
        colors[0] = 1;
    }
    else
    {
        colors[v] = get_third_color(colors[parent], colors[low[v]]);
    }

    for (int u : graph[v])
    {
        if (!visited[u])
        {
            dfs_colors(u, v, graph, order, preorder, low, visited, colors);
        }
    }
}

void work()
{
    int n, m;
    std::cin >> n >> m;

    std::vector<std::vector<int>> graph(n);
    std::vector<int> order(n, -1), preorder;
    std::vector<int> low(n, -1);
    std::vector<int> colors(n, 0);
    std::vector<bool> visited(n, false);

    for (int i = 0; i < m; i++)
    {
        int a, b;
        std::cin >> a >> b;
        a--;
        b--;
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    bool ans = is_biconnected(n, graph, order, preorder, low, visited);

    if (ans)
    {
        std::cout << "TAK ";
        visited.assign(n, 0);
        dfs_colors(0, -1, graph, order, preorder, low, visited, colors);
        for (int c : colors)
        {
            std::cout << c << " ";
        }
        std::cout << "\n";
    }
    else
    {
        std::cout << "NIE\n";
    }
}

int main()
{
    std::ios_base::sync_with_stdio(0);
    std::cin.tie(0);
    std::cout.tie(0);
    int queries;
    std::cin >> queries;
    while (queries--)
    {
        work();
    }
    return 0;
}
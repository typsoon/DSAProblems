#include <bits/stdc++.h>
#define graph vector<vector<int>>
#define unvisited -2

using namespace std;

int z;

// initial execution must be on a parentless vertex
void DFS(graph &my_graph, vector<int> &longest_starting_at, int vertex)
{
    longest_starting_at[vertex] = 1;
    for (auto &&child : my_graph.at(vertex))
    {
        if (longest_starting_at[child] == unvisited)
        {
            DFS(my_graph, longest_starting_at, child);
        }
        longest_starting_at[vertex] = max(
            longest_starting_at[vertex],
            longest_starting_at[child] + 1);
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
        size_t n;
        int m;

        cin >> n >> m;
        graph my_graph(n + 1);
        graph reversed_graph(n + 1);
        vector<int> longest_starting_at(n + 1, unvisited);
        vector<int> longest_ending_at(n + 1, unvisited);

        for (int i = 0; i < m; i++)
        {
            int a, b;
            cin >> a >> b;
            my_graph[a].push_back(b);
            reversed_graph[b].push_back(a);
        }

        // find parentless vertices
        for (size_t i = 1; i <= n; i++)
        {
            if (reversed_graph[i].empty())
            {
                DFS(my_graph, longest_starting_at, i);
            }
        }

        // find vertices without childreen
        for (size_t i = 1; i <= n; i++)
        {
            if (my_graph[i].empty())
            {
                DFS(reversed_graph, longest_ending_at, i);
            }
        }

        for (size_t i = 1; i <= n; i++)
        {
            cout << longest_starting_at[i] + longest_ending_at[i] - 1 << ' ';
        }
        cout << '\n';
    }

    return 0;
}
#include <bits/stdc++.h>

#define cost_val long long
#define unvisited -2
#define visited -1

#define graph vector<vector<int>>

using namespace std;

// class solver
// {
//     vector<cost_val> &costs;
//     vector<cost_val> &dp_standing;
//     vector<cost_val> &dp_not;
// };

struct solver
{
    int n;
    vector<cost_val> costs;
    vector<cost_val> dp_standing;
    vector<cost_val> dp_not_standing;
    vector<int> solution;
    graph tree;

    solver(int n) : n(n), costs(n + 1), dp_standing(n + 1, unvisited), dp_not_standing(n + 1, unvisited), solution(n + 1, unvisited), tree(n + 1)
    {
        for (int i = 1; i <= n; i++)
        {
            cin >> costs[i];
        }
        for (int i = 1; i <= n - 1; i++)
        {
            int a, b;
            cin >> a >> b;
            tree.at(a).push_back(b);
            tree.at(b).push_back(a);
        }
    }

    void DFS(int vertex)
    {
        dp_standing[vertex] = costs[vertex];
        dp_not_standing[vertex] = 0;

        for (auto &&neighbour : tree.at(vertex))
        {
            if (dp_standing[neighbour] != unvisited)
            {
                continue;
            }

            // inner_dfs(tree, costs, dp_standing, dp_not_standing, solution, neighbour);
            DFS(neighbour);
            dp_standing[vertex] += min(dp_not_standing[neighbour], dp_standing[neighbour]);
            dp_not_standing[vertex] += dp_standing[neighbour];
        }
    }

    void setSolution(int vertex, bool standing)
    {
        solution[vertex] = standing;
        for (auto &&neighbour : tree[vertex])
        {
            bool neighbour_standing = (!standing || dp_standing[neighbour] < dp_not_standing[neighbour]);

            if (solution[neighbour] == unvisited)
            {
                // inner_function(tree, solution, dp_standing, dp_not_standing, neighbour, neighbour_standing);
                setSolution(neighbour, neighbour_standing);
            }
        }
    }
};

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int z;
    cin >> z;

    while (z--)
    {
        int n; //\leq 2e6

        cin >> n;

        // DFS(tree, costs, dp_standing, dp_not_standing, solution, 1);
        solver my_solver(n);
        my_solver.DFS(1);

        if (my_solver.dp_standing[1] < my_solver.dp_not_standing[1])
        {
            cout << my_solver.dp_standing[1] << '\n';
            my_solver.setSolution(1, true);
        }
        else
        {
            cout << my_solver.dp_not_standing[1] << '\n';
            my_solver.setSolution(1, false);
        }
        for (size_t i = 1; i < my_solver.solution.size(); i++)
        {
            cout << my_solver.solution[i];
        }
        cout << '\n';
    }

    return 0;
}
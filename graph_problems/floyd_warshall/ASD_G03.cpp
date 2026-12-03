#include <bits/stdc++.h>
#define int long long

using namespace std;

int z;

class AdjMatrix
{
    const size_t n;
    vector<vector<int>> G;
    vector<vector<vector<int>>> dp;

    map<string, int> name_to_ind;

public:
    void add_edge(const string &a, const string &b, const int dist)
    {
        int a_ind = name_to_ind.at(a);
        int b_ind = name_to_ind.at(b);

        G.at(a_ind).at(b_ind) = G.at(b_ind).at(a_ind) = dist;
    }

    vector<vector<int>> solve();

    AdjMatrix(const vector<string> &names) : n(names.size()), G(n, vector<int>(n, INT_MAX)), dp(n)
    {
        // transform(names.begin(), names.end(),
        //           inserter(name_to_ind, name_to_ind.end()),
        //           [i = 0](int val) mutable
        //           { return make_pair(val, i++); });

        for (size_t i = 0; i < names.size(); i++)
        {
            name_to_ind.insert({{names[i], i}});
        }

        for (size_t i = 0; i < n; i++)
        {
            G[i][i] = 0;
        }
    }
};

vector<vector<int>> AdjMatrix::solve()
{
    dp[0] = dp[1] = G;
    for (size_t k = 0; k < n; k++)
    {
        for (size_t i = 0; i < n; i++)
        {
            for (size_t j = 0; j < n; j++)
            {
                dp[1][i][j] = min(dp[0][i][j], dp[0][i][k] + dp[0][k][j]);
            }
        }

        dp[0] = dp[1];
    }

    return dp[0];
}

// #define printer_stream cout << setw(12)

int32_t main()
{
    cin >> z;

    while (z--)
    {
        size_t n;

        cin >> n;
        vector<string> names(n);

        for (size_t i = 0; i < n; i++)
        {
            cin >> names.at(i);
        }

        int m;

        cin >> m;

        AdjMatrix adj_matrix(names);

        while (m--)
        {
            int dist;
            string a, b;
            cin >> a >> b >> dist;

            adj_matrix.add_edge(a, b, dist);
        }

        auto solution = adj_matrix.solve();

        // cout << setw(12) << "";

#define printer_stream cout << setfill(' ') << setw(12) << right
#define small_printer cout << setfill(' ') << setw(8) << right

        // auto printer_stream = cout << setw(12);
        small_printer << "";
        // copy(names.begin(), names.end(), ostream_iterator<string>(small_printer, ""));
        for (auto &&i : names)
        {
            // printer_stream << i << ' ';
            printer_stream << i;
        }
        cout << '\n';

        for (size_t row_num = 0; row_num < n; row_num++)
        {
            small_printer << names.at(row_num);
            // printer_stream << names.at(row_num);
            for (size_t col_num = 0; col_num < n; col_num++)
            {
                printer_stream << solution.at(row_num).at(col_num);
            }
            // copy(solution.at(row_num).begin(),
            //      solution.at(row_num).end(), ostream_iterator<int>(printer_stream, " "));
            cout << '\n';
        }
    }

    return 0;
}
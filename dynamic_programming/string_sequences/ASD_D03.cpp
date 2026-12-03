#include <bits/stdc++.h>

using namespace std;

int z;

pair<int, int> prev_step;

int main()
{
    cin >> z;

    while (z--)
    {
        string src, dest;
        cin >> src >> dest;

        // cout << src.length() << ' ' << dest.length() << '\n';
        int dp[src.length() + 1][dest.length() + 1];
        pair<int, int> prev_step[src.length() + 1][dest.length() + 1];
        for (size_t i = 0; i < dest.length() + 1; i++)
        {
            dp[0][i] = 0;
            prev_step[0][i] = {0, 0};
        }
        for (size_t i = 0; i < src.length() + 1; i++)
        {
            dp[i][0] = 0;
            prev_step[i][0] = {0, 0};
        }

        for (int r = 1; r < src.length() + 1; r++)
        {
            for (size_t c = 1; c < dest.length() + 1; c++)
            {
                pair<int, int> best_route;
                bool moving_diagonally = src[r - 1] == dest[c - 1];
                if (moving_diagonally)
                {
                    best_route = {r - 1, c - 1};
                }
                else if (dp[r][c - 1] > dp[r - 1][c])
                {
                    best_route = {r, c - 1};
                }
                else
                {
                    best_route = {r - 1, c};
                }

                dp[r][c] = dp[best_route.first][best_route.second] + moving_diagonally;
                prev_step[r][c] = best_route;
            }
        }

        // cerr << dp[src.length()][dest.length()] << '\n';
        vector<char> original_letters;
        pair<int, int> actpos = {src.length(), dest.length()};
        while (actpos != make_pair(0, 0))
        {
            // cerr << actpos.first << ' ' << actpos.second << '\n';
            auto temp_pr_step = prev_step[actpos.first][actpos.second];

            if (src[actpos.first - 1] == dest[actpos.second - 1])
            {
                original_letters.push_back(src[actpos.first - 1]);
            }

            actpos = temp_pr_step;
        }

        printf("%d\n", (int)original_letters.size());
        for (int i = original_letters.size() - 1; i >= 0; i--)
        {
            cout << original_letters[i];
        }
        cout << '\n';
    }

    return 0;
}
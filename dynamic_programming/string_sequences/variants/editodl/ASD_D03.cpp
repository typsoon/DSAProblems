#include <bits/stdc++.h>

using namespace std;

int z;

// pair<int, int> my_min(const pair<int, int> &a, const pair<int, int> &b)
// {
//     if (a.first < b.first || (a.first == b.first && a.first > b.first))
//         return a;

//     return b;
// }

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
            dp[0][i] = i;
        }
        for (size_t i = 0; i < src.length() + 1; i++)
        {
            dp[i][0] = i;
        }

        for (int r = 1; r < src.length() + 1; r++)
        {
            for (size_t c = 1; c < dest.length() + 1; c++)
            {
                int my_min = min(
                    dp[r - 1][c - 1] + (src[r - 1] != dest[c - 1]),
                    min(dp[r][c - 1] + 1,
                        dp[r - 1][c] + 1));
                dp[r][c] = my_min;

                if (dp[r - 1][c - 1] + (src[r - 1] != dest[c - 1]) == my_min)
                {
                    prev_step[r][c] = {r - 1, c - 1};
                }
                else if (dp[r][c - 1] + 1 == my_min)
                {
                    prev_step[r][c] = {r, c - 1};
                }
                else
                {
                    prev_step[r][c] = {r - 1, c};
                }
            }
        }

        cerr << dp[src.length()][dest.length()] << '\n';
        vector<char> original_letters;
        pair<int, int> actpos = {src.length(), dest.length()};
        while (actpos != make_pair(0, 0))
        {
            cerr << actpos.first << ' ' << actpos.second << '\n';
            auto temp_pr_step = prev_step[actpos.first][actpos.second];

            if (actpos == make_pair(temp_pr_step.first + 1, temp_pr_step.second + 1) && (src[temp_pr_step.first - 1] == dest[temp_pr_step.second - 1]))
            {
                original_letters.push_back(src[actpos.first]);
            }

            actpos = temp_pr_step;
        }

        for (int i = original_letters.size() - 1; i >= 0; i--)
        {
            cout << original_letters[i];
        }

        printf("\n%d\n", (int)original_letters.size());
    }

    return 0;
}
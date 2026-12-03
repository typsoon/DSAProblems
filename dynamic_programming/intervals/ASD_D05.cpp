#include <bits/stdc++.h>

using namespace std;

#define len_val long long
#define len_val_max LLONG_MAX
#define PLANK_START 0
#define PLANK_END d
// #define PLANK_START -1
// #define PLANK_END d

int z;

inline len_val dist(const vector<len_val> &places, int start, int pos, int end)
{
    return max(places[pos] - places[start], places[end] - places[pos]);
}

void calculate_subproblem(const vector<len_val> &places, vector<vector<len_val>> &dp, vector<vector<int>> &dp_solutions, int start, int end)
{
    if (start + 1 == end)
    {
        dp[start][end] = 0;
        return;
    }

    for (size_t pos = start + 1; pos < (size_t)end; pos++)
    // for (size_t pos = end - 1; pos > (size_t)start; pos--)
    {
        len_val temp = dp[start][pos] + dp[pos][end] + dist(places, start, pos, end);
        if (temp < dp[start][end])
        {
            dp[start][end] = temp;
            dp_solutions[start][end] = pos;
        }
    }
}

void print_solution(const vector<len_val> &places, const vector<vector<int>> &dp_solutions, int start, int end)
{
    auto pos = dp_solutions[start][end];
    if (start + 1 == end)
    {
        return;
    }

    cout << places[pos] << ' ';
    print_solution(places, dp_solutions, start, pos);
    print_solution(places, dp_solutions, pos, end);
}

int32_t main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> z;
    while (z--)
    {
        int d;
        size_t n;

        cin >> d >> n;

        vector<len_val> places;
        places.push_back(PLANK_START);
        places.resize(n + 1);

        // vector<int> places(n + 1);
        // places.front() = PLANK_START;
        for (size_t i = 1; i <= n; i++)
        {
            cin >> places[i];
        }
        sort(places.begin(), places.end());
        if (places.back() != PLANK_END)
        {
            places.push_back(PLANK_END);
        }
        places.shrink_to_fit();

        vector<vector<len_val>> dp(places.size(), vector<len_val>(places.size(), len_val_max));
        vector<vector<int>> dp_solutions(places.size(), vector<int>(places.size(), -1));

        for (size_t len = 1; len < places.size(); len++)
        {
            for (size_t pos = len; pos < places.size(); pos++)
            {
                calculate_subproblem(places, dp, dp_solutions, pos - len, pos);
            }
        }

        cout << dp[0][places.size() - 1] << '\n';
        print_solution(places, dp_solutions, 0, places.size() - 1);
        cout << '\n';
    }

    return 0;
}
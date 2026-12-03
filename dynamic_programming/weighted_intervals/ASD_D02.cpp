#include <bits/stdc++.h>

using namespace std;

long long Z;

int main()
{
    cin >> Z;

    while (Z--)
    {
        long long n, d;
        cin >> n >> d;

        vector<long long> pj(n + 1), vj(n + 1);
        vector<pair<long long, long long>> dp(n + 1);
        vector<bool> included(n + 1, false);
        dp.front() = {0, 0};
        pj.front() = LONG_MIN;
        vj.front() = 0;

        for (size_t i = 1; i <= n; i++)
        {
            cin >> pj[i] >> vj[i];
        }

        long long left_ind = 0;

        for (size_t i = 1; i <= n; i++)
        {
            while (left_ind + 1 < i && pj[left_ind + 1] <= pj[i] - d)
            {
                left_ind++;
            }

            long long temp = dp[left_ind].first + vj[i];
            if (temp > dp[i - 1].first)
            {
                dp[i] = {temp,
                         left_ind};
                included[i] = true;
            }
            else
            {
                dp[i] = {dp[i - 1].first, i - 1};
            }
        }

        cout << dp[n].first << ' ';
        long long actpos = n;
        vector<long long> answer;
        while (actpos)
        {
            if (included[actpos])
                answer.push_back(actpos - 1);
            actpos = dp[actpos].second;
        }

        cout << answer.size() << ' ';
        for (long long i = answer.size() - 1; i >= 0; i--)
        {
            cout << answer[i] << ' ';
        }
        cout << '\n';
    }

    return 0;
}
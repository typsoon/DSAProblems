#include <bits/stdc++.h>

using namespace std;

int Z;

int main()
{
    cin >> Z;

    while (Z--)
    {
        long long n, m;
        cin >> n >> m;

        string seq;
        cin >> seq;
        long long dp[n + 1]{};
        dp[1] = 1;

        for (int i = 0; i < n; i++)
        {
            if (seq[i] == '1')
            {
                for (int temp = i; temp >= 0 && temp >= i - 5; temp--)
                {
                    dp[i + 1] = (dp[i + 1] + dp[temp]) % m;
                }
            }
        }

        cout << dp[n] << '\n';
    }

    return 0;
}
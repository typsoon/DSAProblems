#include <bits/stdc++.h>
#define int long long

using namespace std;

int z;

int32_t main()
{
    cin >> z;
    while (z--)
    {
        size_t n;
        int B;
        cin >> n >> B;

        vector<pair<int, int>> items(n);
        vector<int> dp(B + 1, 0);
        for (size_t i = 0; i < n; i++)
        {
            cin >> items[i].first >> items[i].second;
        }

        for (auto [weight, price] : items)
        {
            for (int pos = B; pos >= weight; pos--)
            {
                dp[pos] = max(dp[pos], price + dp[pos - weight]);
            }
        }
        cout << dp[B] << '\n';
    }

    return 0;
}
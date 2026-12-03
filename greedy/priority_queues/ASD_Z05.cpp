#include <bits/stdc++.h>
#define int long long

using namespace std;

int Z;

int32_t main()
{
    cin >> Z;

    while (Z--)
    {
        int n, T;

        cin >> n >> T;

        priority_queue<int, vector<int>, greater<int>> que;

        for (size_t i = 0; i < n; i++)
        {
            int a;
            cin >> a;

            que.push(a);
        }

        while (que.size() > 1)
        {
            int a = que.top();
            que.pop();
            int b = que.top();
            que.pop();

            que.push(b + T);
        }
        cout << que.top() << '\n';
    }

    return 0;
}
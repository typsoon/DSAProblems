#include <bits/stdc++.h>
#define int long long

using namespace std;

int Z;

struct module
{
    int weight, durability;
    int sum_of_both() { return weight + durability; }
};

int32_t main()
{
    cin >> Z;

    while (Z--)
    {
        int n;

        cin >> n;

        vector<module> modules(n);

        for (auto &i : modules)
        {
            cin >> i.weight >> i.durability;
        }

        sort(modules.begin(), modules.end(), [](module &a, module &b)
             { return a.sum_of_both() < b.sum_of_both(); });

        priority_queue<int> rocket;
        int sum = 0;
        for (auto &&mod : modules)
        {
            if (mod.durability >= sum)
            {
                sum += mod.weight;
                rocket.push(mod.weight);
            }
            else if (mod.weight < rocket.top())
            {
                auto tmp = rocket.top();
                rocket.pop();
                rocket.push(mod.weight);

                sum += mod.weight - tmp;
            }
        }

        cout << rocket.size() << '\n';
    }

    return 0;
}

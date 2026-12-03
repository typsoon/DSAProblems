#include <bits/stdc++.h>
#define int size_t

using namespace std;

int get_rand(int from = 2, int to = numeric_limits<int>::max())
{
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<int> dis(from, to);
    return dis(gen);
}

int z;

#define unset 0

int32_t main()
{
    // cin >> z;
    z = 1;

    while (z--)
    {
        int n, m;

        cin >> n >> m;

        // unordered_map<int, int> mapping;
        vector<int> mapping(m + 1, unset);
        unordered_map<int, int> first_pos;

        int act_xor = 0;
        int best_answer = 0;
        for (size_t pos = 0; pos < n; pos++)
        {
            int num;
            cin >> num;

            if (mapping[num] == unset)
            {
                mapping[num] = get_rand();
            }
            num = mapping[num];

            act_xor ^= num;

            if (first_pos.find(act_xor) != first_pos.end())
            {
                // int temp = first_pos.at(act_xor);
                best_answer = max(best_answer, pos - first_pos.at(act_xor));
            }
            else
            {
                first_pos[act_xor] = pos;
            }
        }

        cout << best_answer << '\n';
    }

    return 0;
}
#include <bits/stdc++.h>
#define height_type int
#define height_type_max 1e8
// dp_init < 0
#define dp_init INT_MAX
#define no_predecessors -1
#define ind_type int

using namespace std;

int z;

struct lis_output
{
    int longest_len;
    ind_type last_in_longest;
    vector<ind_type> predecessors;
};

const lis_output lis(const vector<height_type> &tab)
{
    vector<height_type> dp(tab.size() + 1, dp_init);
    dp.front() = INT_MIN;

    vector<ind_type> dp_ind(tab.size() + 1, no_predecessors);
    vector<ind_type> predecessors(tab.size() + 1, no_predecessors);

    ind_type best_ind = INT_MIN;

    for (size_t i = 0; i < tab.size(); i++)
    {
        auto updated_dp_iter = lower_bound(dp.begin(), dp.end(), tab[i]);
        ind_type index = updated_dp_iter - dp.begin();

        if (dp[index] > tab[i])
        {
            dp[index] = tab[i];
            dp_ind[index] = i;
            predecessors[i] = dp_ind[index - 1];

            best_ind = max(best_ind, index);
        }
    }

    lis_output output{best_ind, dp_ind[best_ind], move(predecessors)};

    return output;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> z;

    while (z--)
    {
        int n;
        cin >> n;

        vector<height_type> people(n);

        for (auto &&person : people)
        {
            cin >> person;
        }

        auto &&lis_out = lis(people);

        cout << n - lis_out.longest_len << "\n";

        vector<bool> remaining(people.size(), false);

        auto act = lis_out.last_in_longest;
        while (act != no_predecessors)
        {
            remaining[act] = true;
            act = lis_out.predecessors[act];
        }

        for (size_t i = 0; i < remaining.size(); i++)
        {
            if (!remaining[i])
            {
                cout << i + 1 << ' ';
            }
            else
            {
                // cerr << i << ' ' << people[i] << '\n';
            }
        }

        cout << '\n';
    }

    return 0;
}
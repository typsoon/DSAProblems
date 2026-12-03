#include <bits/stdc++.h>
#define cell_idx_type int
#define my_set nearest_occ_mapped_to_idx

#define maxn 1e6

using namespace std;

int z;

int main()
{
    cin >> z;

    while (z--)
    {
        int k, n, m;

        cin >> k >> n >> m;

        vector<queue<int>> occurences(n + 1);
        set<int> nearest_occ_mapped_to_idx;
        vector<cell_idx_type> queries(m);

        for (size_t i = 0; i < queries.size(); i++)
        {
            cin >> queries[i];
            occurences[queries[i]].push(i);
        }

        for (size_t i = 0; i < occurences.size(); i++)
        {
            occurences[i].push(maxn + 10 + i);
        }

        int answer = 0;
        for (auto &&queried_el : queries)
        {
            auto prev_occ = occurences[queried_el].front();

            occurences[queried_el].pop();
            auto next_occ = occurences[queried_el].front();

            if (my_set.find(prev_occ) == my_set.end())
            {
                answer++;
                if ((int)my_set.size() == k)
                {
                    auto last_el = prev(my_set.end());
                    // my_map.erase(my_map.rend());
                    my_set.erase(last_el);
                }
                my_set.insert(next_occ);
            }
            else if (!my_set.empty() && (*my_set.begin() == prev_occ))
            {
                // popped at the begining of for
                // occurences[updated].pop();
                my_set.erase(my_set.begin());
                my_set.insert(next_occ);
                continue;
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
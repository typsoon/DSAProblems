#include <bits/stdc++.h>
#define cell_idx_type int
#define not_yet_met -1

#define maxn 1e6 + 10

using namespace std;

int z;

int main()
{
    cin >> z;

    while (z--)
    {
        int k, n, m;

        cin >> k >> n >> m;

        /// occurences[i] are pplaces where i occured in queries
        vector<int> last_pos(n + 1, not_yet_met);
        vector<int> next_occ(m + 1, INT_MAX);
        // vector<queue<int>> occurences(n + 1);
        // vector<bool> is_in_cache(n + 1, false);
        bool is_in_cache[n + 1] = {false};
        int cache_fullness = 0;

        // It holds next occurences ofelements which are currently in cache
        priority_queue<int> nearest_occ;
        vector<cell_idx_type> queries(m);

        for (size_t i = 0; i < queries.size(); i++)
        {
            cin >> queries[i];
            if (last_pos[queries[i]] != not_yet_met)
            {
                next_occ[last_pos[queries[i]]] = i;
            }
            last_pos[queries[i]] = i;
        }

        int answer = 0;
        // for (auto queried_el : queries)
        for (size_t i = 0; i < queries.size(); i++)
        {
            auto queried_el = queries[i];

            if (!is_in_cache[queried_el])
            {
                answer++;
                if (cache_fullness == k)
                {
                    auto furthest_occurence = nearest_occ.top();
                    cell_idx_type furthest_cell_idx = queries[furthest_occurence];

                    nearest_occ.pop();
                    is_in_cache[furthest_cell_idx] = false;
                    // my_map.erase(my_map.rend());
                }
                else
                {
                    cache_fullness++;
                }
            }

            // if (!occurences[queried_el].empty())
            if (next_occ[i] != INT_MAX)
            {
                nearest_occ.push(next_occ[i]);
                is_in_cache[queried_el] = true;
            }
            else
            {
                cache_fullness--;
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
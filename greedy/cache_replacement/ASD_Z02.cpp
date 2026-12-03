#include <bits/stdc++.h>
#define cell_idx_type int
// typedef int cell_idx_type;

#define where_occ_and_ind pair<int, cell_idx_type>
#define m_iter map<int, cell_idx_type>::iterator
#define my_map nearest_occ_mapped_to_idx

#define maxn 1e6

using namespace std;

// inline auto where_occ(const map<int, cell_idx_type> &mp, vector<queue<int>> &occ, cell_idx_type el)
// {
//     return mp.find(occ[el].front());
// }

int z;

int main()
{
    cin >> z;

    while (z--)
    {
        int k, n, m;

        cin >> k >> n >> m;

        vector<queue<int>> occurences(n + 1);
        map<int, cell_idx_type> nearest_occ_mapped_to_idx;
        vector<cell_idx_type> queries(m);

        for (size_t i = 0; i < (size_t)m; i++)
        {
            cin >> queries[i];
            occurences[queries[i]].push(i);
        }

        for (size_t i = 0; i < (size_t)n; i++)
        {
            occurences[i].push(maxn + 10 + i);
        }

        int answer = 0;
        for (int i = 0; i < m; i++)
        {
            cell_idx_type queried_el = queries[i];
            auto last_occ = occurences[queried_el].front();
            occurences[queried_el].pop();
            auto next_occ = occurences[queried_el].front();

            if (!my_map.empty() && (my_map.begin()->first == i))
            {
                // popped at the begining of for
                // occurences[updated].pop();
                my_map.erase(my_map.begin());
                my_map[next_occ] = queried_el;
                continue;
            }

            if (my_map.find(last_occ) == my_map.end())
            {
                answer++;
                if ((int)my_map.size() == k)
                {
                    auto last_el = prev(my_map.end());
                    my_map.erase(last_el);
                }
                my_map[next_occ] = queried_el;
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
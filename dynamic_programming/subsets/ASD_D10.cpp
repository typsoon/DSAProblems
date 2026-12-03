#include <bits/stdc++.h>
#define box_size int
#define item_size box_size
#define mask_type int

// #define uninitialized make_pair(-10, -10)
// #define incorrect make_pair(INT_MAX, INT_MAX)
constexpr std::pair<int, box_size> uninitialized = {-10, -10};
constexpr std::pair<int, box_size> incorrect = {INT_MAX, INT_MAX};

#define maxn 24

// #define max_mask ((1 << (items.size() + 1)) - 1)
// #define max_mask ((1 << (items.size())) - 1)
#define max_mask ((1 << n) - 1)

using namespace std;

int z;

struct solver
{
    const vector<item_size> items;
    const vector<box_size> boxes;
    vector<pair<int, box_size>> dp;

    pair<int, box_size> solve(mask_type set_mask);
};

int exec_count = 0;
// pair<int, box_size>  solve(mask_type set_mask, const vector<item_size> &items, const vector<box_size> &boxes, vector<pair<int, box_size>> &dp)
pair<int, box_size> solver::solve(mask_type set_mask)
{
    exec_count++;

    if (dp[set_mask] != uninitialized)
    {
        return dp[set_mask];
    }

    pair<int, box_size> best_ans = incorrect;

    for (int i = 0; i < (int)items.size(); i++)
    {
        mask_type shifted = (1 << i);
        if (set_mask & shifted)
        {
            // auto [occupied_boxes, occupied_in_last] = solve(set_mask ^ shifted, items, boxes, dp);
            auto [occupied_boxes, occupied_in_last] = dp[set_mask ^ shifted] == uninitialized ? solve(set_mask ^ shifted) : dp[set_mask ^ shifted];
            pair<int, box_size> act_ans;

            if (occupied_boxes == incorrect.first && occupied_in_last == incorrect.second)
            {
                continue;
            }

            if (items[i] + occupied_in_last <= boxes[boxes.size() - occupied_boxes])
            {
                act_ans = {occupied_boxes, items[i] + occupied_in_last};
            }
            else if (occupied_boxes == (int)boxes.size() || items[i] > boxes[boxes.size() - occupied_boxes - 1])
            {
                act_ans = incorrect;
            }
            else
            {
                act_ans = {occupied_boxes + 1, items[i]};
            }

            best_ans = min(best_ans, act_ans);
        }
    }

    dp[set_mask] = best_ans;
    return best_ans;
}

int main()
{
    cin >> z;

    while (z--)
    {
        int n, m;

        cin >> n >> m;

        vector<item_size> items(n);
        for (auto &&i : items)
        {
            cin >> i;
        }

        vector<box_size> boxes(m);
        for (auto &&i : boxes)
        {
            cin >> i;
        }

        // sort(boxes.begin(), boxes.end(), [](item_size a, item_size b)
        //  { return a >= b; });
        sort(boxes.begin(), boxes.end());
        // boxes.push_back(INT_MAX);

        // for_each(items.begin(), items.end(), [](auto el)
        //          { cout << el << ' '; });
        // cout << '\n';

        // auto boxes_spref = gen_spref(boxes);

        vector<pair<int, box_size>> dp(max_mask + 1, uninitialized);
        dp[0] = {1, 0};

        solver my_solver{
            move(items),
            move(boxes),
            move(dp)};

        // solve(max_mask, items, boxes, dp);
        my_solver.solve(max_mask);

        cout << (my_solver.dp[max_mask] != incorrect ? my_solver.dp[max_mask].first : -1) << '\n';
        // cout << (my_solver.dp[max_mask >> 1] != incorrect ? my_solver.dp[max_mask >> 1].first : -1) << '\n';
    }

    return 0;
}
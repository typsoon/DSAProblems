#include <bits/stdc++.h>
#define int long long

using namespace std;

int z;

struct interval
{
    int left, right, money_spent;
};

bool cmp(const interval *a, const interval *b)
{
    return a->left < b->left || (a->left == b->left && a->right < b->right);
}

constexpr interval warden = {INT_MAX,
                             INT_MAX,
                             INT_MAX};

bool can_be_visited(vector<const interval *> intervals)
{
    sort(intervals.begin(), intervals.end(), cmp);

    intervals.push_back(&warden);

    priority_queue<int, vector<int>, greater<int>> ends;

    size_t first_not_processed_interv = 0;
    auto l = intervals.front()->left;

    while (true)
    {
        while (intervals[first_not_processed_interv]->left == l)
        {
            ends.push(intervals[first_not_processed_interv]->right);
            first_not_processed_interv++;
        }

        if (ends.empty())
        {
            if (intervals[first_not_processed_interv]->left == warden.left)
            {
                return true;
            }

            l = intervals[first_not_processed_interv]->left;
        }
        else
        {
            if (ends.top() < l)
            {
                return false;
            }

            ends.pop();
            l++;
        }
    }
}

int32_t main()
{
    cin >> z;

    while (z--)
    {
        size_t N;
        cin >> N;

        vector<interval> intervals(N);

        for (auto &[left, right, money] : intervals)
        {
            cin >> left >> right >> money;
            right--;
        }

        sort(intervals.begin(), intervals.end(), [](const interval &a, const interval &b)
             { return a.money_spent > b.money_spent || (a.money_spent == b.money_spent && cmp(&a, &b)); });

        vector<const interval *> answer;
        int money_spent_in_opt = 0;

        for (auto &&interv : intervals)
        {
            answer.push_back(&interv);
            if (can_be_visited(answer))
            {
                money_spent_in_opt += interv.money_spent;
            }
            else
            {
                answer.pop_back();
            }
        }

        cout << money_spent_in_opt << '\n';
    }

    return 0;
}
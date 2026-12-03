#include <bits/stdc++.h>
#define interval_val int
#define idx_type int
#define photos_count int

#define interval_end pair<interval_val, pair<bool, idx_type>>

int z;

struct interval
{
    interval_val begin;
    interval_val end;
    photos_count taken_before_taking_seat = 0;
    photos_count required_photos_num;
};

using namespace std;

int main()
{
    cin >> z;

    while (z--)
    {
        size_t n;

        cin >> n;

        vector<interval> intervals(n);
        vector<interval_end> ends;

        for (size_t i = 0; i < intervals.size(); i++)
        {
            auto &[begin, end, _, required_photos_num] = intervals[i];
            cin >> begin >> end >> required_photos_num;

            ends.push_back({begin, {false, i}});
            ends.push_back({end, {true, i}});
        }

        sort(ends.begin(), ends.end(), [](auto a, auto b)
             { return a < b; });

        photos_count total_taken = 0;
        for (auto &[point, pr] : ends)
        {
            auto &[is_end, idx] = pr;

            if (!is_end)
            {
                intervals[idx].taken_before_taking_seat = total_taken;
            }
            else
            {
                total_taken += max(intervals[idx].required_photos_num - (total_taken - intervals[idx].taken_before_taking_seat), 0);
            }
        }

        cout << total_taken << '\n';
    }

    return 0;
}
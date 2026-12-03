#include <bits/stdc++.h>
#define item_vec vector<item>

using namespace std;

struct item
{
    int weight, price;
};

int z;

inline int pivot(int start, int end)
{
    return (start + end) / 2;
}

// vector<int> &&knapsack(item_vec &items, int start, int one_past_the_end, int capacity)
vector<int> knapsack(item_vec &items, int start, int one_past_the_end, int capacity)
{
    vector<int> answer(capacity + 1, 0);
    answer.shrink_to_fit();
    for (int item_ind = start; item_ind < one_past_the_end; item_ind++)
    {
        auto &item = items[item_ind];
        for (int curr_capacity = capacity; curr_capacity >= item.weight; curr_capacity--)
        {
            answer[curr_capacity] = max(answer[curr_capacity], item.price + answer[curr_capacity - item.weight]);
        }
    }

    // return move(answer);
    return answer;
}

struct solver
{
    item_vec items;
    vector<bool> taken;

    solver(int n, int B) : items(n), taken(n, false)
    {
        for (auto &[weigth, price] : items)
        {
            cin >> weigth >> price;
        }
    }

    void Hirschberg(int start, int one_past_the_end, int capacity)
    {
        if (start >= one_past_the_end)
        {
            return;
        }

        if (one_past_the_end - start == 1)
        {
            if (items[start].weight <= capacity)
            {
                taken[start] = true;
            }
            return;
        }

        int pivot_ind = pivot(start, one_past_the_end);
        int opt_prefix_weight = 0;
        {
            vector<int> prefix = knapsack(items, start, pivot_ind, capacity);
            vector<int> sufix = knapsack(items, pivot_ind, one_past_the_end, capacity);

            int maxval = INT_MIN;
            for (int i = 0; i <= capacity; i++)
            {
                int temp = prefix[i] + sufix[capacity - i];
                if (temp > maxval)
                {
                    maxval = temp;
                    opt_prefix_weight = i;
                }
            }
            prefix.clear();
            sufix.clear();
        }

        Hirschberg(start, pivot_ind, opt_prefix_weight);
        Hirschberg(pivot_ind, one_past_the_end, capacity - opt_prefix_weight);
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> z;

    while (z--)
    {
        int n, B;
        cin >> n >> B;

        solver my_solver(n, B);

        my_solver.Hirschberg(0, n, B);

        list<int> answer;
        int total_price = 0;

        for (int i = 0; i < n; i++)
        {
            if (my_solver.taken[i])
            {
                answer.emplace_back(i + 1);
                total_price += my_solver.items[i].price;
            }
        }

        cout << total_price << ' ' << answer.size() << '\n';
        for (auto &&i : answer)
        {
            cout << i << ' ';
        }

        cout << '\n';
    }

    return 0;
}
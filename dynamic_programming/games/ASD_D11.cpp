#include <bits/stdc++.h>

#define weight_type int
#define ind_type int

#define dp_val first
#define ind second

using namespace std;

vector<weight_type> gen_spref(const vector<weight_type> &tab)
{
    vector<weight_type> answer(tab.size() + 1);
    answer[0] = 0;

    for (size_t i = 0; i < tab.size(); i++)
    {
        answer[i + 1] = answer[i] + tab[i];
    }

    return answer;
}

vector<weight_type> gen_rev_spref(const vector<weight_type> &tab)
{
    vector<weight_type> answer(tab.size() + 1);
    answer[0] = 0;

    for (size_t i = 0; i < tab.size(); i++)
    {
        answer[i + 1] = answer[i] + tab[tab.size() - 1 - i];
    }

    return answer;
}

int solve(int n, int M, std::vector<weight_type> weights)
{
    // reverse(weights.begin(), weights.end());
    // auto spref = gen_spref(weights);

    vector<weight_type> spref = gen_rev_spref(weights);

    deque<pair<weight_type, ind_type>> dp;
    // list<pair<weight_type, ind_type>> dp;
    dp.push_front({0, -1});

    weight_type act_dp;
    for (size_t i = 0; i < weights.size(); i++)
    {
        act_dp = INT_MIN;
        while (!dp.empty() && spref[i + 1] - spref[dp.front().ind + 1] > M)
        {
            dp.pop_front();
        }

        act_dp = max(act_dp, spref[i + 1] - dp.front().dp_val);

        while (!dp.empty() && dp.back().dp_val >= act_dp)
        {
            dp.pop_back();
        }

        dp.push_back({act_dp, i});
    }

    // Tutaj uzupełnij kod swojego rozwiązania.
    // Wartość n to liczba sztabek, a wartość M to maksymalny udźwig osoby.
    // Ciężary sztabek wylistowane są w kolejności od góry do dołu do stosu.
    // Funkcja powinna obliczyć ile złota wziął Anatol.

    return act_dp;
}

int main()
{
    // cout << solve(5, 3, {1, 2, 1, 2, 1}) << '\n';

    int t, n, M;
    fread(&t, sizeof(int), 1, stdin);
    while (t--)
    {
        fread(&n, sizeof(int), 1, stdin);
        fread(&M, sizeof(int), 1, stdin);
        std::vector<int> input(n);
        fread(input.data(), sizeof(int) * n, 1, stdin);
        printf("%d\n", solve(n, M, std::move(input)));
    }
}

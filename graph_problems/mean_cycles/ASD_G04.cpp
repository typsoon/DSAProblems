#include <bits/stdc++.h>

using namespace std;

typedef double dbltype;

int z;

constexpr dbltype required_precision = 0.00004;
constexpr dbltype maxnlen = 1001;

struct Edge
{
    int to;
    int len;
};

class Graph
{
    vector<vector<Edge>> graph;
    vector<pair<int, Edge>> edges;

    set<int> dis_vertices;

public:
    bool is_cyclic() const;
    dbltype solve_bins();
    bool has_neg_cycle(dbltype avg);

    void add_edge(int start, Edge e)
    {
        graph[start].push_back(e);
        edges.push_back({start, e});

        dis_vertices.insert(start);
        dis_vertices.insert(e.to);
    }

    Graph(int n) : graph(n + 2) {}
};

bool Graph::is_cyclic() const
{
    enum state
    {
        unvisited,
        pre_vis,
        post_vis
    };
    vector<state> v_states(graph.size(), unvisited);

    bool is_cyclic = false;

    function<void(int)> DFS = [&](int vertex)
    {
        if (v_states[vertex] != unvisited || is_cyclic)
        {
            return;
        }
        v_states[vertex] = pre_vis;

        for (auto &&neig : graph[vertex])
        {
            if (v_states[neig.to] == pre_vis)
            {
                is_cyclic = true;
                return;
            }

            DFS(neig.to);
        }
        v_states[vertex] = post_vis;
    };

    for (size_t i = 0; i < graph.size(); i++)
    {
        DFS(i);
    }

    return is_cyclic;
}

dbltype Graph::solve_bins()
{
    dbltype l = 0, r = maxnlen;

    while (r - l > required_precision)
    {
        auto s = (l + r) / 2;
        if (has_neg_cycle(s))
        {
            l = s;
        }
        else
        {
            r = s;
        }
    }

    return (l + r) / 2;
}

bool Graph::has_neg_cycle(dbltype avg)
{
    // vector<dbltype> dist(graph.size(), INT_MAX);
    vector<dbltype> dist(graph.size(), 0);
    // dist[graph.size() - 1] = 0;

    bool did_relax = true;
    size_t epochs = dis_vertices.size() + 1;

    while (epochs--)
    {
        did_relax = false;
        for (auto &&[from, ed] : edges)
        {
            auto new_len = dist[from] + avg - ed.len;
            if (new_len < dist[ed.to])
            {
                did_relax = true;
                dist[ed.to] = new_len;
            }
        }
    }

    return did_relax;
}

constexpr size_t max_code = 30;

size_t hash_letter(char c)
{
    return c - 'a' + 1;
}

size_t hash_two_letters(string a)
{
    return hash_letter(a[0]) + max_code * hash_letter(a[1]);
}
typedef pair<int, int> Ends;

Ends get_ends(string s)
{
    return {hash_two_letters(s.substr(0, 2)), hash_two_letters(s.substr(s.size() - 2))};
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> z;

    while (z--)
    {
        size_t n;

        cin >> n;

        set<string> dis_words;

        Graph graph(max_code * max_code);

        for (size_t i = 0; i < n; i++)
        {
            string temp;
            cin >> temp;

            Ends ends = get_ends(temp);

            graph.add_edge(ends.first,
                           {ends.second,
                            (int)temp.size()});
        }

        if (!graph.is_cyclic())
        {
            cout << "NIE\n";
            continue;
        }

        cout << fixed << setprecision(4) << graph.solve_bins() + 5e-5 << '\n';
    }

    return 0;
}
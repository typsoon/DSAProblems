#include <bits/stdc++.h>
#define int long long

using namespace std;

int z;

class Node
{
    Node *leader = nullptr;
    int size = 1;

public:
    int num;

    Node(int num) : num(num) {}

    Node *find();
    static void join(Node &a, Node &b);
};

Node *Node::find()
{
    if (leader == nullptr)
    {
        leader = this;
    }

    if (leader == this)
    {
        return this;
    }

    leader = leader->find();
    return leader;
}

void Node::join(Node &a, Node &b)
{
    auto a_leader = a.find();
    auto b_leader = b.find();

    if (a_leader->size < b_leader->size)
    {
        swap(a_leader, b_leader);
    }

    a_leader->size += b_leader->size;
    b_leader->leader = a_leader;
}

struct Edge
{
    Node *from, *to;
    int len;
    size_t edge_num;

    friend bool operator<(const Edge &a, const Edge &b)
    {
        return a.len < b.len;
    }
};

class EdgeSet
{
    vector<Edge> edges;
    vector<Node> nodeset;

    bool can_add_edge(const Edge &e) { return e.from->find() != e.to->find(); }
    void add_edge(const Edge &e) { return Node::join(*(e.from), *(e.to)); }

public:
    void add_edge(int from, int to, int len)
    {
        Edge e{&nodeset[from], &nodeset[to], len, edges.size()};
        edges.push_back(e);
    }

    vector<bool> get_answer();

    EdgeSet(int n) : nodeset(n + 1, 0)
    {
        iota(nodeset.begin(), nodeset.end(), 0);
    }
};

vector<bool> EdgeSet::get_answer()
{
    auto edges = this->edges;
    vector<bool> answer(edges.size(), false);

    sort(edges.begin(), edges.end());

    size_t r = 0;
    for (size_t l = 0; l < edges.size(); l++)
    {
        while (r < edges.size() && edges[l].len == edges[r].len)
        {
            answer[edges[r].edge_num] = can_add_edge(edges[r]);
            r++;
        }

        if (can_add_edge(edges[l]))
        {
            add_edge(edges[l]);
        }
    }

    return answer;
}

int32_t main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> z;

    while (z--)
    {
        size_t n, m;

        cin >> n >> m;

        EdgeSet graph(n);

        for (size_t i = 0; i < m; i++)
        {
            int from, to, len;
            cin >> from >> to >> len;

            graph.add_edge(from, to, len);
        }

        auto answer = graph.get_answer();

        for (auto &&i : answer)
        {
            cout << (i ? "TAK" : "NIE") << '\n';
        }
    }

    return 0;
}
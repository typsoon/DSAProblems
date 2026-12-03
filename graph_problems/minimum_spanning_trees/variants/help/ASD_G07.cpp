#include <bits/stdc++.h>

struct Edge
{
    int a;
    int b;
    int weight;

    bool operator<(Edge const &other)
    {
        return weight < other.weight;
    }
};

struct DSU
{
    DSU *parent = nullptr;
    int size = 1;

    DSU *find(DSU *v)
    {
        if (parent == nullptr) {
          parent = this;
        }
        if (v->parent != v)
            v->parent = find(v->parent);
        return v->parent;
    }

    bool join(DSU *v, DSU *u)
    {
        auto a = find(v);
        auto b = find(u);

        if (a == b)
        {
            return false;
        }

        if (a->size > b->size)
        {
            std::swap(a, b);
        }

        a->parent = b;
        b->size += a->size;
        return true;
    }
};

void Kruskal(int n, std::vector<Edge> &edges, std::vector<bool> &isInMST)
{
    std::sort(edges.begin(), edges.end());

    std::vector<DSU> dsu(n);
    int i = 0;

    while (i < edges.size())
    {
        int j = i;
        while (j < edges.size() && edges[i].weight == edges[j].weight)
        {
            if (dsu[edges[j].a].find(&dsu[edges[j].a]) != dsu[edges[j].b].find(&dsu[edges[j].b])) // sprawdzenie czy po dodaniu dalej bęðzie ok i zaznaczenie tego
            {
                isInMST[j] = true;
            }

            j++;
        }

        for (int k = i; k < j; k++)
        {
            // dodaj krawędzie z batcha do drzewa
            if (isInMST[k])
            {
                dsu[edges[k].a].join(&dsu[edges[k].a], &dsu[edges[k].b]);
            }
        }

        i = j;
    }
}

void work()
{
    int n, m;
    std::cin >> n >> m;

    std::vector<Edge> edges(m);
    std::vector<Edge> MST;
    std::vector<bool> isInMST(m);

    for (int i = 0; i < m; i++)
    {
        std::cin >> edges[i].a >> edges[i].b >> edges[i].weight;
    }

    Kruskal(n, edges, isInMST);

    for (int i = 0; i < m; i++)
    {
      std::cout << (isInMST[i] ? "TAK" : "NIE") << "\n";
    }

}

int main()
{
    int queries;
    std::cin >> queries;
    while (queries--)
    {
        work();
    }
    return 0;
}

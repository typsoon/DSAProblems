#include <bits/stdc++.h>

using namespace std;

int get_rand()
{

    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<> dis(1, INT_MAX);
    return dis(gen);
}

class Node
{
    static void push(Node *node);
    static int get_size(Node *node);
    static void update(Node *node);

    Node *left = nullptr, *right = nullptr;
    size_t h = get_rand();
    int size = 1;

    friend class Trip;

public:
    int val;
    bool rev = false;

    static int get_left_val(Node *nd);
    static int get_right_val(Node *nd);
};

int Node::get_left_val(Node *nd)
{
    if (nd == nullptr)
    {
        return -1;
    }

    push(nd);
    while (nd->left != nullptr)
    {
        nd = nd->left;
        push(nd);
    }
    return nd->val;
}

int Node::get_right_val(Node *nd)
{
    if (nd == nullptr)
    {
        return -1;
    }

    push(nd);
    while (nd->right != nullptr)
    {
        nd = nd->right;
        push(nd);
    }
    return nd->val;
}

void Node::push(Node *node)
{
    if (node == nullptr || node->rev == false)
    {
        return;
    }

    swap(node->left, node->right);
    for (auto &&i : {node->left, node->right})
    {
        if (i != nullptr)
        {
            i->rev = (i->rev != node->rev);
        }
    }

    node->rev = false;
}

int Node::get_size(Node *node)
{
    if (node == nullptr)
    {
        return 0;
    }

    return node->size;
}

void Node::update(Node *node)
{
    if (node == nullptr)
    {
        return;
    }

    node->size = 1 + get_size(node->left) + get_size(node->right);
}

class Trip
{
    // pair<Node *, Node *> splitL(Node *R, int x);

public:
    static pair<Node *, Node *> split_idx(Node *R, int idx);
    static Node *join(Node *p, Node *q);

    static Node *build_trip(vector<Node> &nodes);
};

Node *Trip::join(Node *p, Node *q)
{
    if (p == nullptr)
    {
        return q;
    }
    if (q == nullptr)
    {
        return p;
    }

    if (p->h > q->h)
    {
        Node::push(p);
        p->right = join(p->right, q);
        Node::update(p);
        return p;
    }
    else
    {
        Node::push(q);
        q->left = join(p, q->left);
        Node::update(q);
        return q;
    }
}

pair<Node *, Node *> Trip::split_idx(Node *R, int idx)
{
    if (R == nullptr)
    {
        return {nullptr, nullptr};
    }

    Node::push(R);

    if (Node::get_size(R->left) < idx)
    {
        auto [a, b] = split_idx(R->right, idx - Node::get_size(R->left) - 1);

        R->right = a;
        Node::update(R);
        return {R, b};
    }
    else
    {
        auto [a, b] = split_idx(R->left, idx);
        R->left = b;
        Node::update(R);
        return {a, R};
    }
}

/// @brief normally I should sort by keys here but in this problem it's not necessary
Node *Trip::build_trip(vector<Node> &nodes)
{
    if (nodes.size() == 0)
    {
        return nullptr;
    }

    vector<Node *> old;

    for (size_t i = 0; i < nodes.size(); i++)
    {
        old.push_back(&nodes[i]);
    }

    while (old.size() > 1)
    {
        vector<Node *> new_nd;
        for (size_t i = 0; i < old.size(); i += 2)
        {
            if (i == old.size() - 1)
            {
                new_nd.push_back(old[i]);
                continue;
            }

            new_nd.push_back(join(old[i], old[i + 1]));
        }

        old = move(new_nd);
    }

    return old.front();
}

int z;

int main()
{
    cin >> z;

    while (z--)
    {
        int n, q;
        cin >> n >> q;

        vector<Node> barrels(n);
        for (size_t i = 0; i < barrels.size(); i++)
        {
            barrels[i].val = i + 1;
        }
        Node *root = Trip::build_trip(barrels);

        while (q--)
        {
            int left, right;
            cin >> left >> right;

            auto [left_part, mid_end_part] = Trip::split_idx(root, left - 1);
            auto [mid_part, right_part] = Trip::split_idx(mid_end_part, right - left + 1);

            cout << Node::get_left_val(mid_part) << ' ' << Node::get_right_val(mid_part) << '\n';
            mid_part->rev = true;

            root = Trip::join(Trip::join(left_part, mid_part), right_part);
        }
    }

    return 0;
}
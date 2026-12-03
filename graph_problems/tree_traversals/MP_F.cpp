#include<iostream>
#include<functional>
#include<stdexcept>

using namespace std;

class order
{
private:
    friend istream& operator>>(istream &stream, order &ord);
    friend class solver;

    char ID;
    size_t size;
    int * data;
    int * dataToPos;

    int getRoot(int start, int length)
    {
        switch (ID)
        {
        case PREORDER : return data[start];
        case INORDER : return unknown;
        case POSTORDER : return data[start+length-1];
        }

        return unknown;
    };

    int leftSubtreeSize(int start, int root)
    {
        if (ID == INORDER)
            return dataToPos[root]-start;
        
        return unknown;        
    }

public:
    static const int unknown = -1;
    static const char PREORDER = 1;
    static const char INORDER = 2;
    static const char POSTORDER = 3;
    void resize(int n) 
    {
        delete[] data;
        delete[] dataToPos;
        size = n;

        data = new int[size];
        dataToPos = new int[size];
    }
    
    order(int n = 0) : size(n) {data = new int[size];dataToPos = new int[size];};
    ~order() 
    {
        delete[] data;
        delete[] dataToPos;    
    };
};

istream& operator>>(istream &stream, order &ord)
{
    string name;
    stream >> name;

    if(name[1] == 'R') ord.ID = order::PREORDER;
    else if(name[1] == 'N') ord.ID = order::INORDER;
    else if(name[1] == 'O') ord.ID = order::POSTORDER;

    for (size_t i = 0; i < ord.size; i++)
    {
        stream >> ord.data[i];
        ord.dataToPos[ord.data[i]] = i;
    }

    return stream;
}

class solver
{
private:
    order ord[2];
    char missing;
    int n;

public:
    void printAnswer();

    solver(int n) : n(n)
    {
        ord[0].resize(n);
        ord[1].resize(n);

        cin >> ord[0];
        cin >> ord[1];

        if(ord[0].ID != order::PREORDER && ord[1].ID != order::PREORDER) missing = order::PREORDER;
        else if(ord[0].ID != order::INORDER && ord[1].ID != order::INORDER) missing = order::INORDER;
        else if(ord[0].ID != order::POSTORDER && ord[1].ID != order::POSTORDER) missing = order::POSTORDER;
    }
};

void solver::printAnswer()
{
    string answer = "";
    bool error = false;

    function<void(int, int, int)> recPrint = [&](int startInFirst, int startInSecond, int subTreeSize)
    {
        if(!subTreeSize || error)
            return;
        if(subTreeSize == 1)
        {
            answer += to_string(ord[0].data[startInFirst]) + ' ';
            return;
        }

        int root = max(ord[0].getRoot(startInFirst, subTreeSize), ord[1].getRoot(startInSecond, subTreeSize));
        int leftSubtreeSize = max(ord[0].leftSubtreeSize(startInFirst, root), ord[1].leftSubtreeSize(startInSecond, root));
        if(leftSubtreeSize == order::unknown)
        {
            bool pre;
            int preStart = startInFirst;
            int postStart = startInSecond;
            if(ord[0].ID == order::PREORDER)
                pre = 0;
            else 
            {
                pre = 1;
                swap(preStart, postStart);
            }

            order &preorder = ord[pre];
            order &postorder = ord[!pre];

            int firstInLeftSubtree = preorder.data[startInFirst+1];
            leftSubtreeSize = postorder.dataToPos[firstInLeftSubtree] - postStart +1;
        }

        if(missing == order::INORDER && (leftSubtreeSize == 0 || leftSubtreeSize == n-1) && !error)
        {
            answer = "ERROR";
            error = true;
            return;
        }
// 
        if(missing == order::PREORDER && !error)
            answer += to_string(root) + " ";

        startInFirst += (ord[0].ID == order::PREORDER);
        startInSecond += (ord[1].ID == order::PREORDER);
        recPrint(startInFirst, startInSecond, leftSubtreeSize);

        if(missing == order::INORDER && !error)
            answer += to_string(root) + " ";

        startInFirst += (ord[0].ID == order::INORDER) + leftSubtreeSize;
        startInSecond += (ord[1].ID == order::INORDER) + leftSubtreeSize;
        recPrint(startInFirst, startInSecond, subTreeSize - leftSubtreeSize -1);

        if(missing == order::POSTORDER && !error)
            answer += to_string(root) + " "; 
    };

    recPrint(0, 0, n);
    cout << answer << '\n';
}

int main()
{
    int z;

    cin >> z;

    while (z--)
    {
        int n;

        cin >> n;

        solver S(n);
        S.printAnswer();
    }
    

    return 0;
}
#include<iostream>
#include<vector>
#include<functional>
#include<string>

using namespace std;

class order
{
public:
    friend istream& operator>>(istream &stream, order &ord);

    char ID = 0;
    size_t size = 0;
    vector<int> data = vector<int>(0);
    
    static const int unknown = -1;
    static const char PREORDER = 1;
    static const char INORDER = 2;
    static const char POSTORDER = 3;

    int getRoot(int start, int length) const
    {
        switch (ID)
        {
        case PREORDER : return data[start];
        case INORDER : return unknown;
        case POSTORDER : return data[start+length-1];
        }

        return unknown;
    }

    int dataToPos(int what, int start, int length)
    {
        for (int i = 0; i <= length-i-1; i++)
        {
            if(data[start+i] == what)
                return start+i;
            else if (data[start+length-i-1] == what)
                return start+length-i-1;
        }
        
        throw("Wrong data");
    }

    bool empty() const {return size == 0;}

    char getID() const {return ID;}

    int getSize() {return data.size()-2;}

    void resize(int n)
    {
        data.resize(n+2);
        size = n;
    }

    void clear() {data.clear();size=0;}

    order() {}
    order(char ID) : ID(ID) {}
};

istream& operator>>(istream &stream, order &ord)
{
    for (size_t i = 1; i <= ord.size; i++)
    {
        stream >> ord.data[i];
    }

    return stream;
}

int n;

order preorder = order(order::PREORDER);
order inorder = order(order::INORDER);
order postorder = order(order::POSTORDER);

const order &firstOrder() {if(preorder.empty()) return inorder; else return preorder;}
const order &secondOrder() {if(postorder.empty()) return inorder; else return postorder;}


inline int getRoot(int startInFirst, int startInSecond, int subTreeSize)
{
    return max(firstOrder().getRoot(startInFirst, subTreeSize), secondOrder().getRoot(startInSecond, subTreeSize));
}

int getLeftSubtreeSize(int startInFirst, int startInSecond, int subTreeSize)
{
    // CHECK THIS !!!!!!!!!!
    int answer;
    if(inorder.empty())
    {
        int firstInLeftSubtree = preorder.data[startInFirst+1];
        int answer = postorder.dataToPos(firstInLeftSubtree, startInSecond, subTreeSize) - startInSecond +1;
        return answer;
    }
    else
    {
        int root = getRoot(startInFirst, startInSecond, subTreeSize);
        if(firstOrder().getID() == order::INORDER)
            answer = inorder.dataToPos(root, startInFirst, subTreeSize) - startInFirst;
        else answer = inorder.dataToPos(root, startInSecond, subTreeSize) - startInSecond;
    }

    return answer;
}

void init(int n)
{
    for(int i = 0; i < 2; i++)
    {
        string name;
        cin >> name;

        switch (name[1])
        {
        case 'R':
            preorder.resize(n);
            cin >> preorder;
            break;

        case 'N':
            inorder.resize(n);
            cin >> inorder;
            break;

        case 'O':
            postorder.resize(n);
            cin >> postorder;
            break;
        }
    }
}

void printAnswer()
{
    vector<int> answer;

    function<void(int, int, int)> recPrint = [&](int startInFirst, int startInSecond, int subTreeSize)
    {
        if(!subTreeSize)
            return;
        if(subTreeSize == 1)
        {
            answer.push_back(firstOrder().data[startInFirst]);
            return;
        }

        int root = getRoot(startInFirst, startInSecond, subTreeSize);
        int leftSubtreeSize = getLeftSubtreeSize(startInFirst, startInSecond, subTreeSize);

        if(inorder.empty() && (leftSubtreeSize == 0 || leftSubtreeSize == subTreeSize-1))
        {
            throw((string) "ERROR");
            return;
        }
// 
        if(preorder.empty())
            answer.push_back(root);

        startInFirst += (firstOrder().getID() == order::PREORDER);
        recPrint(startInFirst, startInSecond, leftSubtreeSize);

        if(inorder.empty())
            answer.push_back(root);

        startInFirst += (firstOrder().getID() == order::INORDER) + leftSubtreeSize;
        startInSecond += (secondOrder().getID() == order::INORDER) + leftSubtreeSize;
        recPrint(startInFirst, startInSecond, subTreeSize - leftSubtreeSize -1);

        if(postorder.empty())
            answer.push_back(root);
    };

    try
    {
        recPrint(1, 1, n);
    }
    catch(string s)
    {
        cout << s << '\n';
        return;
    }

    for (auto q : answer)
        cout << q << ' ';
    cout << '\n';    
}

void clearAll()
{
    preorder.clear();
    inorder.clear();
    postorder.clear();
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int z;

    cin >> z;

    while (z--)
    {
        cin >> n;

        init(n);
        printAnswer();
        clearAll();
    }
    

    return 0;
}
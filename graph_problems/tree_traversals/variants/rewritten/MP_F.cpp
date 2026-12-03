#include<iostream>
#include<vector>
#include<functional>

using namespace std;

class order
{
public:
    friend istream& operator>>(istream &stream, order &ord);

    char ID = 0;
    size_t size = 0;
    vector<int> data = vector<int>(0);
    vector<int> dataToPos = vector<int>(0); 
    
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

    bool empty() const {return size == 0;}

    char getID() const {return ID;}

    void resize(int n)
    {
        data.resize(n+2);
        dataToPos.resize(n+2);
        size = n;
    }

    void clear() {data.clear(); dataToPos.clear();size = 0;}

    order() {}
    order(char ID) : ID(ID) {}
};

istream& operator>>(istream &stream, order &ord)
{
    for (size_t i = 1; i <= ord.size; i++)
    {
        stream >> ord.data[i];
        ord.dataToPos[ord.data[i]] = i;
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
        int answer = postorder.dataToPos[firstInLeftSubtree] - startInSecond +1;
        return answer;
    }
    else
    {
        int root = getRoot(startInFirst, startInSecond, subTreeSize);
        if(firstOrder().getID() == order::INORDER)
            answer = inorder.dataToPos[root] - startInFirst;
        else answer = inorder.dataToPos[root] - startInSecond;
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
    string answer = "";
    bool error = false;

    auto addToAnswer = [&answer](int added) {answer.append(to_string(added) + " ");};

    function<void(int, int, int)> recPrint = [&](int startInFirst, int startInSecond, int subTreeSize)
    {
        if(!subTreeSize || error)
            return;
        if(subTreeSize == 1)
        {
            addToAnswer(firstOrder().data[startInFirst]);
            return;
        }

        int root = getRoot(startInFirst, startInSecond, subTreeSize);
        int leftSubtreeSize = getLeftSubtreeSize(startInFirst, startInSecond, subTreeSize);

        if(inorder.empty() && (leftSubtreeSize == 0 || leftSubtreeSize == subTreeSize-1) && !error)
        {
            answer.assign("ERROR");
            error = true;
            return;
        }
// 
        if(preorder.empty() && !error)
            addToAnswer(root);

        startInFirst += (firstOrder().getID() == order::PREORDER);
        recPrint(startInFirst, startInSecond, leftSubtreeSize);

        if(inorder.empty() && !error)
            addToAnswer(root);

        startInFirst += (firstOrder().getID() == order::INORDER) + leftSubtreeSize;
        startInSecond += (secondOrder().getID() == order::INORDER) + leftSubtreeSize;
        recPrint(startInFirst, startInSecond, subTreeSize - leftSubtreeSize -1);

        if(postorder.empty() && !error)
            addToAnswer(root);
    };

    recPrint(1, 1, n);
    cout << answer << '\n';
}

void clearAll()
{
    preorder.clear();
    inorder.clear();
    postorder.clear();
}

int main()
{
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
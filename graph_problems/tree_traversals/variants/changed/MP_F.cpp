#include<iostream>
#include<vector>
#include<functional>

using namespace std;

class order
{
private:
    friend istream& operator>>(istream &stream, order &ord);
    friend class solver;

    char ID = 0;
    size_t ordSize = 0;
    vector<int> data = vector<int>(0);
    vector<int> dataToPos = vector<int>(0); 
public:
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

    bool empty() const {return ordSize == 0;}

    char getID() const {return ID;}

    void resize(int n)
    {
        data.resize(n+2);
        dataToPos.resize(n+2);
        ordSize = n;
    }

    order() {}
    order(char ID) : ID(ID) {};

    ~order() {data.clear(); dataToPos.clear();}
};

istream& operator>>(istream &stream, order &ord)
{
    for (size_t i = 1; i <= ord.ordSize; i++)
    {
        stream >> ord.data[i];
        ord.dataToPos[ord.data[i]] = i;
    }

    return stream;
}

class solver
{
private:
    order preorder = order(order::PREORDER);
    order inorder = order(order::INORDER);
    order postorder = order(order::POSTORDER);

    int size;

    inline int getRoot(int startInFirst, int startInSecond, int subTreeSize) const 
    {
        return max(firstOrder().getRoot(startInFirst, subTreeSize), secondOrder().getRoot(startInSecond, subTreeSize));
    }

    int getLeftSubtreeSize(int startInFirst, int startInSecond, int subTreeSize) const
    {
        int answer;
        if(inorder.empty())
            answer = leftSubTreeSizeForPreAndPost(startInFirst, startInSecond);
        else 
        {
            int root = getRoot(startInFirst, startInSecond, subTreeSize);
            if(firstOrder().getID() == order::INORDER)
                answer = inorder.dataToPos[root] - startInFirst;
            else answer = inorder.dataToPos[root] - startInSecond;
        }

        return answer;
    }

    int leftSubTreeSizeForPreAndPost(int startInFirst, int startInSecond) const
    {
        int firstInLeftSubtree = preorder.data[startInFirst+1];
        int answer = postorder.dataToPos[firstInLeftSubtree] - startInFirst +1;
        return answer;
    }

    const order &firstOrder() const {if(preorder.empty()) return inorder; else return preorder;}
    const order &secondOrder() const {if(postorder.empty()) return inorder; else return postorder;}
public:
    void printAnswer();

    solver(int n) : size(n)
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

            default:
                throw("Wrong data");
            }
        }
    }
};

void solver::printAnswer()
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

        if(inorder.empty() && (leftSubtreeSize == 0 || leftSubtreeSize == size-1) && !error)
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

    recPrint(1, 1, size);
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
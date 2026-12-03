#include<iostream>
#include<cstring>

using namespace std;

const long long PRIMES[30] = { 53, 97, 193, 389, 769, 1543, 3079, 6151, 12289, 24593, 49157, 98317, 196613, 393241, 786433, 1572869, 3145739, 
6291469, 12582917, 25165843, 50331653, 100663319, 201326611, 402653189, 805306457, 1610612741, 3221225473, 6442450939, 12884901893, 25769803799};

class node
{
friend class hashTable;

private:
    char * name = nullptr;
    int score = -10;

    void destroy()
    {
        if (name != nullptr)
        {
            delete[] name;
            name = nullptr;
        }
        score = -10;
    }
public:
// name not null
    bool isPresent() {return name != nullptr;}
    bool isActive() {return isPresent() && score != -10;}
    void deactivate() {score = -10;}

    node(){}
    node(char * name, int score) : name(name), score(score) {}
};

class hashFunction
{
    // friend class hFunc;

    private:
    long long prime, mod;

    public:

    void setMod(long long mod) {this->mod = mod;}
    long long operator()(char name[]);

    hashFunction(long long prime, long long mod) : prime(prime), mod(mod) {};
};

long long hashFunction::operator()(char name[])
{
    long long result = 0;
    long long primePower = 1;

    for (int i = 0; name[i]; i++)
    {
        result = (result + (name[i] - 'A'+1)*primePower) % mod;
        primePower = (primePower * prime) % mod;
    }
    return result;
}

// TODO: zrobić destruktor
class hashTable
{
    private:
    int modPrInd;

    hashFunction f1;
    
    hashFunction f2;
    // hFunc f2;

    node * tab;

    long long used = 0;
    long long inActive = 0;

    node &fNode(char * name);

    void rehash(bool enlarge);

    public:

    long long getSize() {return PRIMES[modPrInd];}

    void insert(char name[], int score);

    int find(char name[]);

    int del(char name[]);

    // hashTable(int p1, int p2, int modPrInd) : modPrInd(modPrInd), f1(p1, getSize()), f2(f1) {tab = new node[getSize()]();}
    hashTable(int p1, int p2, int modPrInd) : modPrInd(modPrInd), f1(p1, getSize()), f2(p2, getSize()) {tab = new node[getSize()]();}
    ~hashTable()
    {
        for (int i = 0; i < getSize(); i++)
            tab[i].destroy();
        
        delete[] tab;
    }
};


node &hashTable::fNode(char * name)
{
    long long pos = f1(name);
    long long incrHash = f2(name);
    incrHash += (incrHash == 0);

    while (true)
    {
        if (!tab[pos].isPresent())
            return tab[pos];

        if (tab[pos].isPresent() && !strcmp(name, tab[pos].name))
            return tab[pos];
        
        pos = (pos + incrHash) % getSize();
    }
}

void hashTable::rehash(bool enlarge)
{
    used = 0;
    inActive = 0;
    int prevSize = getSize();

    node * oldTab = tab;

    if (enlarge)
    {
        modPrInd++;
        f1.setMod(getSize());
        f2.setMod(getSize());
    }

    tab = new node[getSize()];

    for (int i = 0; i < prevSize; i++)
    {
        if (oldTab[i].isActive())
            insert(oldTab[i].name, oldTab[i].score);
        else oldTab[i].destroy();
    }

    delete[] oldTab;
}

// TODO: zastanowić się nad tym kodem
void hashTable::insert(char name[], int score)
{
    node &temp = fNode(name);
    if (!temp.isPresent())
    {
        used++;
        temp.name = name;
    }
    else 
    {
        delete[] temp.name;
        temp.name = name;
        if (!temp.isActive())
            inActive--;
    }
    temp.score = max(temp.score, score);


    if (used - inActive > getSize()*0.8)
        rehash(true);
    else if(used > getSize()*0.8)
        rehash(false);
}

int hashTable::find(char name[])
{
    node &temp = fNode(name);
    
    if (temp.isActive())
        return temp.score;

    return -1;
}

int hashTable::del(char name[])
{
    node &temp = fNode(name);
    int lastScore;

    if (temp.isActive())
    {
        lastScore = temp.score;
        temp.deactivate();
        
        inActive++;
    }
    else throw (string) "ERROR";
    
    return lastScore;
}

char * createCharTab()
{
    string temp;
    cin >> temp;

    char * answer = new char[temp.length()+1];
    strcpy(answer, temp.data());

    answer[temp.length()] = 0;
    return answer;    
}

int main()
{
    // ios_base::sync_with_stdio(0);
    // cin.tie(0);cout.tie(0);

    int z;
    cin >> z;

    while (z--)
    {
        int n;
        cin >> n;

        int i = 0;
        while (PRIMES[i] < n+1)
            i++;

        hashTable tabl(59, 61, 0);
        // hashTable tabl(59, 193, 0);
        // hashTable tabl(59, 193, i);
        // hashTable tabl(59, 61, i);
        // hashTable tabl(97, 193, i);

        while (n--)
        {
            string order;

            cin >> order;

// TODO: wprowadzić dobre dane
            char * temp;
            int found;

            switch (order[0])
            {
            case 'I':
                temp = createCharTab();
                int number;
                cin >> number;
                tabl.insert(temp, number);
                break;
            
            case 'F':
                temp = createCharTab();
                found = tabl.find(temp);
                if (found != -1)
                    cout << found << '\n';
                else cout << "ERROR\n"; 
                
                delete[] temp;
                break;
            
            case 'D':
                temp = createCharTab();
            
                try
                {
                    int score = tabl.del(temp);
                    printf("%s %i\n", temp, score);
                }
                catch(string error)
                {
                    cout << error << '\n';
                }

                delete[] temp;
                break;
            }
        }
    }

    return 0;
}
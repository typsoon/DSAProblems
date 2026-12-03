#include<iostream>
#include<cstring>

using namespace std;

const long long PRIMES[30] = { 53, 97, 193, 389, 769, 1543, 3079, 6151, 12289, 24593, 49157, 98317, 196613, 393241, 786433, 1572869, 3145739, 
6291469, 12582917, 25165843, 50331653, 100663319, 201326611, 402653189, 805306457, 1610612741, 3221225473, 6442450939, 12884901893, 25769803799};
// const long long PRIMES[30] = { 98317, 97, 193, 389, 769, 1543, 3079, 6151, 12289, 24593, 49157, 98317, 196613, 393241, 786433, 1572869, 3145739, 
// 6291469, 12582917, 25165843, 50331653, 100663319, 201326611, 402653189, 805306457, 1610612741, 3221225473, 6442450939, 12884901893, 25769803799};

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
            delete name;
            name = nullptr;
        }
        score = -10;
    }
public:
    bool isPresent() {return name != nullptr;}
    void operator=(const node &nd) {name = nd.name; score = nd.score;}
    // void remove() {score = -10;};
    node(){}
    node(char * name, int score) : name(name), score(score) {}
    node(const node &nd) {name = nd.name; score = nd.score;}
};

class hashFunction
{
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
        result = (result + (name[i] - 'A')*primePower) % mod;
        primePower = (primePower * prime) % mod;
    }
    return result;
}

// TODO: zrobić destruktor
class hashTable
{
    private:

    const int MAXLOOP;
    int modPrInd = 0;

    hashFunction f1;
    hashFunction f2;

    node * tab1, * tab2;
    long long used = 0;

    void rehash();

    public:
    
    long long getSize() {return PRIMES[modPrInd];}

    node &insert(char name[], int score);

    int find(char name[]);

    int del(char name[]);

    hashTable(int p1, int p2, int maxLp) : MAXLOOP(maxLp), modPrInd(0), f1(p1, getSize()), f2(p2, getSize()) {tab1 = new node[getSize()](); tab2 = new node[getSize()]();}
    ~hashTable()
    {
        for (int i = 0; i < getSize(); i++)
        {
            tab1[i].destroy();
            tab2[i].destroy();
        }
        
        delete[] tab1; delete[] tab2;
    }
};

void hashTable::rehash()
{   
// TODO: pozmieniać tą metodę bo nie zwalnia zawartośći nodes
    node * oldFirstTab = tab1, * oldSecondTab = tab2;
    
    modPrInd++;
    f1.setMod(getSize());
    f2.setMod(getSize());
    tab1 = new node[getSize()];
    tab2 = new node[getSize()];

    for (int i = 0; i < PRIMES[modPrInd-1]; i++)
    {
        if (oldFirstTab[i].isPresent())
            insert(oldFirstTab[i].name, oldFirstTab[i].score);

        if (oldSecondTab[i].isPresent())
            insert(oldSecondTab[i].name, oldSecondTab[i].score);    
    }

    delete[] oldFirstTab;
    delete[] oldSecondTab;
}

// TODO: zastamowić się nad tym kodem
node &hashTable::insert(char name[], int score)
{
    auto updateAndReturn = [&](node &what) -> node&
    {
        // what.name = name;
        what.score = max(what.score, score);
        return what;
    };

    long long hash = f1(name);
    if (tab1[hash].isPresent() && !strcmp(name, tab1[hash].name) )
        return updateAndReturn(tab1[hash]);

    hash = f2(name);
    if (tab2[hash].isPresent() && !strcmp(name, tab2[hash].name) )
        return updateAndReturn(tab2[hash]);

    node inserted(name, score);
    
    for (int i = 0; i < MAXLOOP; i++)
    {
        // TODO: naprawić jakoś ten żle zaprojektowany kod
        node * tmp = &tab1[f1(name)];
        swap(inserted, *tmp);
        if (!inserted.isPresent())
            return insert(name, score);
            
        tmp = &tab2[f2(name)];
        swap(inserted, *tmp);
        if (inserted.isPresent())
            return insert(name, score);
    }

    rehash();
    return insert(inserted.name, inserted.score);
}

int hashTable::find(char name[])
{
    node &temp = insert(name, -1);

    if (temp.score == -1)
    {
        temp.destroy();
        return -1;
    }
    
    return temp.score;
}

int hashTable::del(char name[])
{
    node &temp = insert(name, -1);

    if (temp.score == -1)
    {
        temp.destroy();
        throw (string) "ERROR";
    }
    
    int lastScore = temp.score;
    temp.destroy();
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

        // hashTable tabl(31, 37, 1000);
        hashTable tabl(59, 61, 1000);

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
                found = tabl.find(createCharTab());
                if (found != -1)
                    cout << found << '\n';
                else cout << "ERROR\n"; 
                break;
            
            case 'D':
                char * temp = createCharTab();
            
                try
                {
                    int score = tabl.del(temp);
                    printf("%s %i\n", temp, score);
                }
                catch(string error)
                {
                    cout << error << '\n';
                }
                
                break;
            }
        }
    }

    return 0;
}
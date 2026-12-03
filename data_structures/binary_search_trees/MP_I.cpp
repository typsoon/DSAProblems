#include<iostream>
#include<functional>

using namespace std;

template<typename T1, typename T2>
class node
{
private:
    int subTreeSize = 1;
    node<T1, T2> * left = nullptr;
    node<T1, T2> * right = nullptr;

    template<typename A, typename B>
    friend ostream &operator << (ostream &stream, node<A, B> &nd);

    template<typename A, typename B>
    friend class map;

    T1 key;
    T2 value;
public:
    T1 getKey() const {return key;}
    T2 getName() const {return value;}
    node(T1 k, T2 n = T2()) : key(k), value(n) {};
    node() {};
};

template<typename T1, typename T2>
ostream &operator << (ostream &stream, node<T1, T2> &nd)
{
    stream.width(9);
    stream.fill('0');
    stream << nd.getKey() << ' ' << nd.getName() << '\n';
    return stream;
}

template<typename T1, typename T2>
class map
{
private:
// This has to be null whenever database is empty
    node<T1, T2> * root = nullptr;

// This works if start is not null
    node<T1, T2> * nearest (node<T1, T2> * start, const T1 &key,
    function<void(node<T1, T2>&)> process = [](node<T1, T2> &nd){}) const
    {
        if (start == nullptr)
            throw "error";


        if (start->getKey() == key)
            return start;

        process(*start);

        node<T1, T2> * whereToGo = (start->getKey() < key) ? start->right : start->left;
        return (whereToGo == nullptr) ? start : nearest(whereToGo, key);
    };
public:
// T2& operator[](T1 key) – operator zwraca referencję do pola typu T2 elementu o kluczu key. Jeśli takiego elementu nie ma w słowniku, zostaje dodany.
    T2& operator[](T1 key);

// node<T1,T2>* find(T1 key) – zwraca wskaźnik do elementu o kluczy key. Gdy elementu nie ma, metoda zwraca nullptr.
    node<T1,T2>* find(T1 key);

// bool delet(T1 key) – usuwa ze słownika element o kluczu key. Zwraca true, gdy usuwanie się powiodło, false, gdy nie ma w słowniku elementu o wskazanym kluczu.
    bool delet(T1 key);

// void print() – wypisuje wszystkie elementy słownika posortowane rosnąco według kluczy. Jeśli baza jest pusta, funkcja wypisuje EMPTY.
    void print();

// void clean() – czyści słownik.
    void clean()
    {
        while (root != nullptr)
            delet(root->getKey());
    }

// int test(T1 a, T1 b) – zwraca liczbę elementów słownika, dla których pole key jest w przedziale (a,b). Możesz założyć, że a < b.
    int test(T1 a, T1 b);
// node<T1,T2>* select(int k) – zwraca wskaźnik do k-tego elementu słownika. Inaczej mówiąc, wskaźnik do elementu, którego poprzedza dokładnie k−1 elementów słownika. Jeżeli takiego numeru nie ma, funkcja zwraca nullptr.
    node<T1,T2>* select(int k);

//     konstruktor tworzący pusty słownik
    map() {};
     ~map() {clean();}

};

// OK
template<typename T1, typename T2>
void map<T1, T2>::print()
{
    function<void(node<T1, T2>*)> recPrint = [&recPrint](node<T1, T2> * start)
    {
        if (start->left != nullptr)
            recPrint(start->left);

        cout << *start;

        if (start->right != nullptr)
            recPrint(start->right);
    };

    if (root == nullptr)
        cout << "EMPTY\n";
    else recPrint(root);
}

template<typename T1, typename T2>
T2& map<T1, T2>::operator[](T1 key)
{
    if (root == nullptr)
    {
        node<T1, T2> * added = new node<T1, T2>(key);
        root = added;
        return added->value;
    }

    node<T1, T2> * found = nearest(root, key);

    if (found->getKey() == key)
        return found->value;

    // TODO: dodaj element,spraawdz czy subTreeSize sie dobrze zachowuje
    node<T1, T2> * added = new node<T1, T2>(key);

    if (found->getKey() < key)
    {
        added->subTreeSize += (found->right != nullptr) ? found->right->subTreeSize : 0;
        added->right = found->right;
        found->right = added;
    }
    else
    {
        added->subTreeSize += (found->left != nullptr) ? found->left->subTreeSize : 0;
        added->left = found->left;
        found->left = added;
    }

    // Dodalem to
    node<T1, T2> * evaluated = root;
    while (evaluated != nullptr)
    {   
        if (evaluated == added)
            break;

        evaluated->subTreeSize++;
        evaluated = (evaluated->getKey() < key) ? evaluated->right : evaluated->left;
    }

    return added->value;
}


// OK
template<typename T1, typename T2>
node<T1,T2>* map<T1, T2>::find(T1 key)
{
    if (root == nullptr)
        return nullptr;

    node<T1, T2> * found = nearest(root, key);

    return (found->getKey() == key) ? found : nullptr;
}

template<typename T1, typename T2>
bool map<T1, T2>::delet(T1 key)
{
    // TODO : przemyslec mape 0 i 1 elementowa i potencjalną zmianę roota
    if (root == nullptr || find(key) == nullptr)
        return false;

    node<T1, T2> ** ptrToPtrToFound = nullptr;
    node<T1, T2> * found = root;

    while (found->getKey() != key)
    {
        // Dodałem to
        found->subTreeSize--;

        ptrToPtrToFound = (found->getKey() < key) ? &found->right : &found->left;
        found = *ptrToPtrToFound;
    }

    node<T1, T2> * temp = found->left;

    if (temp == nullptr)
    {
        //TODO: usun i wepnij nastepnego w to miejsce
        if (found == root)
            root = root->right;
        else
            *ptrToPtrToFound = found->right;
    }
    else
    {
        node<T1, T2> ** ptrToPtrToTemp = &found->left;
        while (temp->right != nullptr)
        {
            // Dodałem to
            temp->subTreeSize--;

            ptrToPtrToTemp = &temp->right;
            temp = temp->right;
        }
        // Dodałem to
        temp->subTreeSize = found->subTreeSize-1;


        *ptrToPtrToTemp = temp->left;
        temp->left = found->left;
        temp->right = found->right;

        // wepnij temp w dobre miejsce
        if (found == root)
            root = temp;
        else
            *ptrToPtrToFound = temp;
    }

    delete found;
    return true;
}

template<typename T1, typename T2>
int map<T1, T2>::test(T1 a, T1 b)
{
    // TODO: sprawdzić edgecasy
    if (root == nullptr)
        return 0;

    node<T1, T2> * evaluated = root; 
    int greaterThanA = 0;
    int lessThanB = 0;

    while (evaluated != nullptr)
    {
        if (evaluated->getKey() > a)
        {
            greaterThanA += evaluated->subTreeSize; 
            if (evaluated->left != nullptr)
                greaterThanA -= evaluated->left->subTreeSize;
        }
        else if (evaluated->getKey() == a)
        {
            greaterThanA += (evaluated->right == nullptr) ? 0 : evaluated->right->subTreeSize;
            break;
        }

        evaluated = (evaluated->getKey() < a) ? evaluated->right : evaluated->left;
    }
    
    evaluated = root;
    while (evaluated != nullptr)
    {
        if (evaluated->getKey() < b)
        {
            lessThanB += evaluated->subTreeSize;
            if (evaluated->right != nullptr) 
                lessThanB -= evaluated->right->subTreeSize;
        }
        else if (evaluated->getKey() == b)
        {
            lessThanB += (evaluated->left == nullptr) ? 0 : evaluated->left->subTreeSize;
            break;
        }

        evaluated = (evaluated->getKey() < b) ? evaluated->right : evaluated->left;
    }

    return greaterThanA + lessThanB - root->subTreeSize;
}

template<typename T1, typename T2>
node<T1, T2> * map<T1, T2>::select(int k)
{
    if (root == nullptr || root->subTreeSize < k || k <= 0)
        return nullptr;
    
    node<T1, T2> * actNode = root;
    int howManyEvaluated = 0;

    while (true)
    {
        int lessThanAct = howManyEvaluated;
        lessThanAct += (actNode->left != nullptr) ? actNode->left->subTreeSize : 0; 
        
        if (lessThanAct == k-1)
            break;
        
        if (lessThanAct+1 <= k-1)
        {
            actNode = actNode->right;
            howManyEvaluated = lessThanAct+1;
        }
        else //if (lessThanAct > k-1)
            actNode = actNode->left;   
    }
        
    return actNode;
}

using namespace std;

inline void solve() {
    int number, number2;
    string name;
    string cmd;
    map<int, string> T;
    int n; cin >> n;

    while (n--) {
        cin >> cmd;

        if (cmd == "INSERT") {
            cin >> number >> name;
            node<int, string>* u = T.find(number);
            if (u == nullptr) {
                T[number] = name;
            }
            else {
                cout << "ERROR\n";
            }
        }
        else if (cmd == "FIND") {
            cin >> number;
            node<int, string>* u = T.find(number);
            if (u == nullptr) {
                cout << "NO\n";
            }
            else {
                cout << "YES " << *u;
            }
        }
        else if (cmd == "DELETE") {
            cin >> number;
            if (T.delet(number)) {
                cout << "OK\n";
            }
            else {
                cout << "ERROR\n";
            }
        }
        else if (cmd == "PRINT") {
            T.print();
        }
        else if (cmd == "TEST") {
            cin >> number >> number2;
            cout << T.test(number, number2) << '\n';
        }
        else if (cmd == "SELECT") {
            int k; cin >> k;
            node<int, string>* u = T.select(k);
            if (u == nullptr) {
                cout << "ERROR\n";
            }
            else {
                cout << *u;
            }
        }
    }

}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    int t; cin >> t;

    while (t--) solve();

    return 0;
}
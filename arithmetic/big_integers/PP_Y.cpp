#include<iostream>
#include<list>

using namespace std;

class number
{
private:
    list<int> cyfry;
    int znak;

    friend int operator < (const number &A, const number &B);
    friend int naModulMniejsze(const number &a, const number &b);
    friend number operator * (const number &A, const number &B);
    friend ostream& operator << (ostream &stream, const number &A);
    friend istream& operator >> (istream &stream, number &A);
public:
    number& operator += (const number &A);
    number& operator -= (const number &A);
    number operator ++ ();
    number operator ++ (int);
    number operator -- ();
    number operator -- (int);

    number();
    number(string liczba);
};

number operator * (const number &A, const number &B)
{
    number Odp;
    number pom;

    Odp.znak = A.znak * B.znak;
    pom.znak = Odp.znak;

    int wpamieci = 0;

    int ileDzies = 0;

    for (auto Biter = B.cyfry.rbegin(); Biter != B.cyfry.rend(); Biter++)
    {
        pom.cyfry.clear();
        wpamieci = 0;

        auto Aiter = A.cyfry.rbegin();

        while (Aiter != A.cyfry.rend())
        {
            pom.cyfry.emplace_front(*Aiter * *Biter + wpamieci);
            wpamieci = pom.cyfry.front() / 10;
            pom.cyfry.front() %= 10;

            Aiter++;
        }
        
        if(wpamieci)
            pom.cyfry.emplace_front(wpamieci);

        for(int i = 0; i < ileDzies; i++)
            pom.cyfry.emplace_back(0);
        
        ileDzies++;
        
        Odp += pom;
    }

    return Odp;
}

int naModulMniejsze(const number &a, const number &b)
{
    if(a.cyfry.size() != b.cyfry.size())
        return (a.cyfry.size() < b.cyfry.size() ? 1 : -1);

    auto aIter = a.cyfry.begin();
    auto bIter = b.cyfry.begin();

    while (aIter != a.cyfry.end())
    {
        if(*aIter != *bIter)
            return (*aIter < *bIter ? 1 : -1);
        
        aIter++;
        bIter++;
    }

    return 0;
}

int operator < (const number &A, const number &B)
{
    if(A.znak != B.znak)
        return -1* (A.znak < B.znak ? 1 : -1);

    return -1* A.znak * naModulMniejsze(A, B);

    return 0;
}

number& number::operator += (const number &A)
{
    int wpamieci = 0;
    number * modWiekszy;
    number * modMniejszy;
    // const number * modMniejszy;

    auto dodaj = [&wpamieci, &modWiekszy, &modMniejszy](int &gdzie, int co)
    {
        gdzie = modWiekszy->znak * gdzie + modMniejszy->znak * co + wpamieci;
        
        if(modWiekszy->znak == 1 && gdzie < 0)
        {
            wpamieci = -1;
            gdzie += 10;
        }
        else
        {
            wpamieci = gdzie / 10;
            gdzie %= 10;
            gdzie = abs(gdzie);
        }
    };

    number t = A;
    if(naModulMniejsze(*this, A) == 1)
    {
        // t = A;
        modWiekszy = &t;
        modMniejszy = this;
    }
    else
    {
        modWiekszy = this;
        modMniejszy = &t;
    }

    bool czyzamianaznakow = false;

    if(modWiekszy->znak != modMniejszy->znak && modWiekszy->znak == -1)
    {
        modWiekszy->znak *= -1;
        modMniejszy->znak *= -1;
        czyzamianaznakow = true;
    }

    auto Bit = modWiekszy->cyfry.rbegin();
    auto Ait = modMniejszy->cyfry.rbegin();

    while (Ait != modMniejszy->cyfry.rend())
    {
        dodaj(*Bit, *Ait);

        Ait++;
        Bit++;
    }

    while(wpamieci && Bit != modWiekszy->cyfry.rend())
    {
        dodaj(*(Bit), 0);
        Bit++;
    }

    while (wpamieci)
    {   
        modWiekszy->cyfry.emplace_front(0);
        dodaj(modWiekszy->cyfry.front(), 0);
    }
    

    *this = *modWiekszy;
    if(czyzamianaznakow)
        this->znak *= -1;
    
    if(this->cyfry.size() == 1 && this->cyfry.front() == 0)
        this->znak = 0;

    while (this->cyfry.front() == 0 && this->cyfry.size() > 1)
        this->cyfry.pop_front();
    
    return *this;
}

number& number::operator -= (const number &A)
{
    number t = A;
    t.znak *= -1;

    *this = *this += t;

    return *this;
}

number number::operator++ ()
{
    return *this += number("1");
}

number number::operator++ (int)
{
    number t = *this;
    *this += number("1");

    return t;
}

number number::operator-- ()
{
    return *this += number("-1");
}

number number::operator-- (int)
{
    number t = *this;
    *this += number("-1");

    return t;
}


number::number()
{
    znak = 0;

    cyfry.emplace_back(0);
}

number::number(string liczba)
{
    if(liczba.length() == 1 && liczba[0] == 0)
    {
        znak = 0;
        cyfry.emplace_back(0);

        return;
    }

    if(liczba[0] == '-')
        znak = -1;
    else znak = 1;

    for(int i = (znak == -1);i < (int)liczba.length();i++)
    {
        cyfry.emplace_back(liczba[i] - '0');
    }
}

ostream& operator <<(ostream &stream, const number &A)
{
    if(A.znak == 0)
    {
        stream << 0;
        return stream;
    }

    if(A.znak == -1)
    {
        stream << '-';
    }

    for(auto it = A.cyfry.begin();it != A.cyfry.end();it++)
        stream << *it;

    return stream;
}

istream& operator >>(istream &stream, number &A)
{
    string num;
    stream >> num;

    A = number(num);

    return stream;
}


int main() {
  ios_base::sync_with_stdio(false);


  string s;
  number C;
  number D("123");
  cout << C << " " << D << endl;

  int z;
  cin >> z;
  while (z--) {
     cin >> s;

     if ( (s[0] >= '0' && s[0] <= '9') || (s.size()>0 && s[1] >= '0' && s[1] <= '9')) {
        number A(s);
        cin >> s;
        if (s[0] == '+') cout << ++A << endl;
        else cout << --A << endl;
     }
   else {
      number A;
      number B;
      cin >> A;

      if (s.size() == 1) {
         cin >> B;
         switch (s[0]) {
            case '+' : A += B;  cout << A << endl; break;
            case '-' : A -= B;  cout << A << endl; break;
            case '*' : C = A * B; 
             cout << C << endl; break;
            case '<' : cout << (A < B) << endl;
         }
      }
      else
         switch (s[0]) {
           case '+' : cout << A++ << " "; cout << A << endl; break;
           case '-' : cout << A-- << " "; cout << A << endl; break;
        }
      }
  }
  return 0;
}
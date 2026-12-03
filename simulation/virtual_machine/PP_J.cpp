#include<stdio.h>
#include<ctype.h>
#include<string.h>
#define maxn 512
#define rej 9

int n;
int k;
int MEM[maxn];
int wynikowe[maxn];

int IR, PC, AC, OP;

// Numerujemy od 0
int itybit(int l, int i)
{
    return (l >> i) & 1;
}

int ostatniekbitow(int l, int k)
{
    return l & ((1 << k)-1);
}


int UZP2tonum(int l)
{
    if(itybit(l, 15) == 1)
        return l - 2*(1 << 15);
    
    return l;
}

int numtoUZP2(int l)
{
    if(l < 0)
        return ostatniekbitow(2*(1 << 15) + l, 16);

    return ostatniekbitow(l, 16);
}

// int czywzakr(int l)
// {
//     if(l < 0 || l > 511)
//         return 0;

//     return 1;
// }

int decode(int co)
{
    int zn = itybit(co, 15);
    co = ostatniekbitow(co, rej);

    if(zn == 1)
        // co *= -1;
        co = numtoUZP2(-1 * co);
    
    return co;
}

// Dobrze
void wczytipreprocess()
{
    for(int licznik = 0;licznik < n;licznik++)
    {
        int poz, val = 0;
        char instr[40] = {};


        scanf("%d", &poz);
        scanf("%s", instr); //usuwanie :
        
        scanf("%s", instr);
        if(!isalpha(instr[0]))
        {
            sscanf(instr, "%d", &val);  //Liczba w uzp2

            MEM[poz] = val;
        }
        else
        {
            int wyn = 0;

            {   //Instrukcja
            if(strcmp(instr, "NULL") == 0)  val = 0;  
            else if(strcmp(instr, "STOP") == 0)  val = 1;  
            else if(strcmp(instr, "LOAD") == 0)  val = 2;  
            else if(strcmp(instr, "STORE") == 0)  val = 3;  
            else if(strcmp(instr, "JUMP") == 0)  val = 4;  
            else if(strcmp(instr, "JNEG") == 0)  val = 5;  
            else if(strcmp(instr, "JZERO") == 0)  val = 6;

            else if(strcmp(instr, "ADD") == 0)  val = 8;  
            else if(strcmp(instr, "SUB") == 0)  val = 9;
            else if(strcmp(instr, "SHL") == 0)  val = 10;
            else if(strcmp(instr, "SHR") == 0)  val = 11;
            else if(strcmp(instr, "AND") == 0)  val = 12;  
            else if(strcmp(instr, "OR") == 0)  val = 13;  
            else if(strcmp(instr, "NOT") == 0)  val = 14;  
            else if(strcmp(instr, "XOR") == 0)  val = 15; 

            wyn ^= val;
            wyn <<= 2;
            }
            

            scanf("%s", instr);

            {   //Typ adresowania
            if(instr[0] == '.') val = 0;
            else if(instr[0] == '@') val = 1;
            else if(instr[0] == '*') val = 2;
            else if(instr[0] == '+') val = 3;

            wyn ^= val;
            wyn <<= rej;
            }
            

            scanf("%d", &val);

            if(val < 0)
            {
                wyn ^= (1 << 15);
                val *= -1;
            }

            wyn ^= val;
            MEM[poz] = wyn;
        }
        
        fgets(instr, 500, stdin);
    }

    for(int i = 0;i < k;i++)
        scanf("%d", &wynikowe[i]);
}

int cykl()
{
    IR = MEM[PC];
    PC++;

    // if(ostatniekbitow(IR, 16) >= (1 << 9))
    //     OP = decode(IR);
    // else OP = IR;
    
    OP = decode(IR);
    IR = ostatniekbitow(IR, 15);

    IR >>= rej;

    int typadr = ostatniekbitow(IR, 2);
    IR >>= 2;
    IR = ostatniekbitow(IR, 4);

    switch (typadr)
    {
    case 0:     //.
        break;

    case 1:     //@
        // if(czywzakr(OP) == 0)
        //     return 0;
        
        OP = MEM[OP];
        break;
    
    case 2:     //*
        // if(czywzakr(OP) == 0 || czywzakr(MEM[OP]) == 0)
        //     return 0;

        OP = MEM[MEM[OP]];
        break;

    case 3:     //+
        // if(czywzakr(numtoUZP2(UZP2tonum(AC) + UZP2tonum(OP))) == 0)
        //     return 0;

        OP = MEM[numtoUZP2(UZP2tonum(AC) + UZP2tonum(OP))];
    }


    switch(IR)
    {
    case 0:     //NULL
        break;
    
    case 1:     //STOP
        return 0;
        break;
        
    case 2:     //LOAD
        AC = OP;
        break;
        
    case 3:     //OP
        // if(czywzakr(OP) == 0)
        //     return 0;

        MEM[OP] = AC;
        break;
        
    case 4:     //JUMP
        PC = OP;
        break;
        
    case 5:     //JNEG
        if(UZP2tonum(AC) < 0)
            PC = OP;
        break;
        
    case 6:     //JZERO
        if(AC == 0)
            PC = OP;
        break;


    case 8:     //ADD
        AC = numtoUZP2(UZP2tonum(AC) + UZP2tonum(OP));
        break;
   
    case 9:     //SUB
        AC = numtoUZP2(UZP2tonum(AC) - UZP2tonum(OP));
        break;
        
    case 10:     //SHL
        AC <<= OP;
        AC = ostatniekbitow(AC, 16);
        break;
        
    case 11:     //SHR
        AC >>= OP;
        break;
        
    case 12:     //AND
        AC &= OP;
        break;
        
    case 13:     //OR
        AC |= OP;
        break;
        
    case 14:     //NOT
        AC = ~AC;
        break;
        
    case 15:     //XOR
        AC ^= OP;
        break;
    }

    return 1;
}


int main()
{
    int z;
    scanf("%d", &z);

    for(int zestaw = 0;zestaw < z;zestaw++)
    {
        AC = PC = IR = OP = 0;
        scanf("%d%d", &n, &k);
        for(int i = 0;i < maxn;i++)
            MEM[i] = 0;

        wczytipreprocess();

        while(cykl() == 1);
        
        for(int i=0;i < k;i++)
            printf("%d ", UZP2tonum(MEM[wynikowe[i]]));
        printf("\n");
    }

    return 0;
}
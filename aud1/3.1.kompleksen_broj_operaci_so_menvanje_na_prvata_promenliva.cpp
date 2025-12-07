#include <iostream>
using namespace std;

typedef struct Kompleksen_broj
{
    float realen_del;
    float imaginaren_del;
}Kompleksen_broj;

void read(Kompleksen_broj * k)
{
    cin>>k->realen_del>>k->imaginaren_del;
}

void operacija(Kompleksen_broj &k1,Kompleksen_broj &k2,char op)
{
    if(op=='+')
    {
        k1.realen_del+=k2.realen_del;
        k1.imaginaren_del+=k2.imaginaren_del;
    }
    else if(op=='-')
    {
        k1.realen_del-=k2.realen_del;
        k1.imaginaren_del-=k2.imaginaren_del;
    }
    else if(op=='*')
    {
        k1.realen_del*=k2.realen_del;
        k1.imaginaren_del*=k2.imaginaren_del;
    }
}


void print(Kompleksen_broj k1,Kompleksen_broj k2,char op)
{
    operacija(k1,k2,op);
    if(k1.imaginaren_del<0)
        cout<<k1.realen_del<<k1.imaginaren_del<<"i"<<endl;
    else if(k1.imaginaren_del>0)
        cout<<k1.realen_del<<"+"<<k1.imaginaren_del<<"i"<<endl;
    else
        cout<<k1.realen_del;
}


int main()
{
    Kompleksen_broj k1,k2;
    char op;
    read(&k1);
    cin>>op;
    read(&k2);
    print(k1,k2,op);
    return 0;
}
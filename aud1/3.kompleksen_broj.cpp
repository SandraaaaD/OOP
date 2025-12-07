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

void print(Kompleksen_broj k)
{
    if(k.imaginaren_del<0)
        cout<<k.realen_del<<k.imaginaren_del<<"i"<<endl;
    else if(k.imaginaren_del>0)
        cout<<k.realen_del<<"+"<<k.imaginaren_del<<"i"<<endl;
    else
        cout<<k.realen_del;
}

int main()
{
    Kompleksen_broj k;
    read(&k);
    print(k);
    return 0;
}


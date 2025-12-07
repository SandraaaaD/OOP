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


float operacija_real(Kompleksen_broj k1,Kompleksen_broj k2,char op)
{
    float real=0;
    if(op=='+')
    {
        real=k1.realen_del+k2.realen_del;
    }
    else if(op=='-')
    {
        real=k1.realen_del-k2.realen_del;
    }
    else if(op=='*')
    {
        real=k1.realen_del*k2.realen_del;
    }

    return real;
}

float operacija_img(Kompleksen_broj k1,Kompleksen_broj k2,char op)
{

    float img=0;
    if(op=='+')
    {
        img=k1.imaginaren_del+k2.imaginaren_del;
    }
    else if(op=='-')
    {
        img=k1.imaginaren_del-k2.imaginaren_del;
    }
    else if(op=='*')
    {
        img=k1.imaginaren_del*k2.imaginaren_del;
    }

    return img;
}

void print(Kompleksen_broj k1,Kompleksen_broj k2,char op)
{
    float realen_del=operacija_real(k1,k2,op);
    float imaginaren_del= operacija_img(k1,k2,op);
    if(imaginaren_del<0)
        cout<<realen_del<<imaginaren_del<<"i"<<endl;
    else if(imaginaren_del>0)
        cout<<realen_del<<"+"<<imaginaren_del<<"i"<<endl;
    else
        cout<<realen_del;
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
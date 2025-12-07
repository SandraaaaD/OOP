#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Product
{
protected:
    string ime;
    float cena;
public:
    Product(string ime=" ", float cena=2)
    {
        this->ime=ime;
        this->cena=cena;
    }

    friend ostream & operator << (ostream & out,Product *p)
    {
        out<<p->ime<<" "<<p->cena<<endl;
        return out;
    }


};


class Discount //interface
{

public:
    virtual float getPrice()=0;
    virtual float getPriceSoPopust()=0;

    //virtual void print()=0; //vidi doma od kaj stefan




};

class FoodProduct :public Product,public Discount
{
    int br_cal;
public:
    FoodProduct(string ime="", float cena=2, int br_cal=0) : Product(ime, cena)
    {
        this->br_cal=br_cal;
    }

    virtual float getPrice()
    {
        return cena;
    }
    virtual float getPriceSoPopust()
    {
        return cena-(cena*0.5);
    }

    void print()
    {
        cout<<"FoodProduct"<<ime<<" "<<cena<<" "<<br_cal<<endl;
        cout<<getPriceSoPopust()<<endl;
    }

    friend ostream & operator << (ostream & out,const FoodProduct &p)
    {
        out<<"FoodProdukt "<<p.br_cal<<" ";
        Product temp(p);
        //out<<temp;
        return out;
    }

};

class DigitalProduct :public Product, public Discount
{
    int mb;
public:
    DigitalProduct(string ime="", float cena=2, int mb=0) : Product(ime, cena)
    {
        this->mb=mb;
    }

    virtual float getPrice()
    {
        return cena;
    }
    virtual float getPriceSoPopust()
    {
        return cena-(cena*0.25);
    }

     void print()
    {
        cout<<"DigitalProduct"<<ime<<" "<<cena<<" "<<mb<<endl;
        cout<<getPriceSoPopust()<<endl;
    }


    friend ostream & operator << (ostream & out,const DigitalProduct &p)
    {
        out<<"FoodProdukt "<<p.mb<<" ";
        Product temp(p);
        //out<<temp;
        return out;
    }
};

float total_discount(Discount ** produkti,int n)
{

    float vkupen_popust=0;
    for(int i=0;i<n;i++)
    {
        vkupen_popust+=(produkti[i]->getPrice()-produkti[i]->getPriceSoPopust());
    }
    return vkupen_popust;
}

int main()
{
    int n;
    cin>>n;
    Discount ** produkti=new Discount * [n];
    string ime;
    float cena;
    int br_cal;
    int mb;
    int tip;

    for(int i=0;i<n;i++)
    {
        cin>>tip>>ime>>cena;
        if(tip==1)
        {
            cin>>br_cal;
            produkti[i]=new FoodProduct(ime,cena,br_cal);
        }

        else if(tip==2)
        {
            cin>>mb;
            produkti[i]=new DigitalProduct(ime,cena,mb);
        }
    }

    /*for(int i=0;i<n;i++)
    {
        DigitalProduct *p=dynamic_cast<DigitalProduct*>(produkti[i]);
        if(p){
            p->print();
            continue;
        }
        FoodProduct *k=dynamic_cast<FoodProduct*>(produkti[i]);
        if(k){
            k->print();
            continue;
        }
    }*/

    for(int i=0;i<n;i++)
    {
        cout<<produkti[i];
    }

   // cout<<total_discount(produkti,n);
    return 0;

}
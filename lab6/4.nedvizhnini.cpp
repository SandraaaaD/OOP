#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Nediviznina
{
protected:
    char *adresa;
    int kvadratura;
    int cena;
public:
    Nediviznina(char *adresa=" ", int kvadratura=2, int cena=1000)
    {
        adresa=new char[strlen(adresa)+1];
        strcpy(this->adresa,adresa);
        this->kvadratura=kvadratura;
        this->cena=cena;
    }

    Nediviznina(const Nediviznina & other)
    {
        adresa=new char[strlen(other.adresa)+1];
        strcpy(adresa,other.adresa);
        kvadratura=other.kvadratura;
        cena=other.cena;
    }

    friend istream & operator >> (istream & in, Nediviznina & n)
    {
        return in>>n.adresa>>n.kvadratura>>n.cena;
    }

    int cela_cena()
    {
        return kvadratura*cena;
    }

    void print()
    {
        cout<<adresa<<" "<<kvadratura<<" "<<cena<<endl;
    }

    float danokNaImot()
    {
        return float(cela_cena())*5/100;
    }

    ~Nediviznina()
    {
        delete [] adresa;
    }
};

class Vila :public Nediviznina
{
private:
    int danok_luksuz;
public:
    Vila(char *adresa=" ", int kvadratura=2, int cena=1000, int danok_luksuz=2) : Nediviznina(adresa,kvadratura,cena)
    {
        this->danok_luksuz=danok_luksuz;
    }

    Vila(Nediviznina &n,int danok_luksuz) : Nediviznina(n)
    {
        this->danok_luksuz=danok_luksuz;
    }

    Vila(const Vila & other) : Nediviznina(other)
    {
        danok_luksuz=other.danok_luksuz;
    }

    friend istream & operator >> (istream & in, Vila & v) //
    {
        Nediviznina temp(v);
        in>>v;
        in>>v.danok_luksuz;
        return in;
    }

    void print()
    {
        cout<<"Villa ";
        Nediviznina::print();
        cout<<danok_luksuz<<endl;
    }

    float danokNaImot()
    {
        float zgolemvanje= Nediviznina::danokNaImot()*danok_luksuz/100;
        //return zgolemvanje;
        return Nediviznina::danokNaImot()+zgolemvanje;
    }

    ~Vila()
    {
        delete [] adresa;
    }
};

int main()
{
    Nediviznina n;
    cout<<n.danokNaImot()<<endl;
    Vila v("dsdsd",5,500,2); //neraboti prvio konsturktor
    cout<<v.danokNaImot();
    return 0;
}
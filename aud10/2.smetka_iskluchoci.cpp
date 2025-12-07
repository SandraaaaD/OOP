#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class NemaPari
{
private:
    double saldo;
    double suma;
public:
    NemaPari(double saldo, double suma)
    {
        this->saldo=saldo;
        this->suma=suma;
    }
    void message()
    {
        cout<<"Sakash da izvadish "<<suma<<" , a imash samo "<<suma<<endl;
    }
};

class DebitAccount
{
protected:
    char ime_prezime[100];
    long int broj;
    double saldo;
public:
    DebitAccount(char *ime_prezime="", long broj=11111, double saldo=0) //ke raboti i bez saldo arg oti 0 ke mu go klaj defaultno
    {
        strcpy(this->ime_prezime,ime_prezime);
        this->broj=broj;
        this->saldo=saldo;
    }

    DebitAccount(const DebitAccount & other)
    {
        strcpy(ime_prezime,other.ime_prezime);
        broj=other.broj;
        saldo=other.saldo;
    }

    void print()
    {
        cout<<ime_prezime<<" "<<broj<<" "<<saldo<<endl;
    }

    void depostit(double suma)
    {
        saldo+=suma;
    }

    void podigni(double suma)
    {
        /*if(saldo>=suma)
            saldo-=suma;
        else
        {
            cout<<"Nema dovolno pari za celoto podignuvanje. Vi falat ushte "<<suma-saldo<<"denari."<<endl;
            saldo=0;
        }*/

        if(suma>saldo)
            throw NemaPari(saldo,suma);
        saldo-=suma; //nemora else oti ako proraboti iskl nikogash nema stignime do ova linija
    }
};

class CreditAccount :public DebitAccount
{
private:
    double limit;
    const double kamata=0.05;
    double vo_minus;
public:
    CreditAccount(char *ime_prezime="", long broj=1111, double saldo=5000, double limit=1000) : DebitAccount(ime_prezime,broj,saldo)
    {
        this->limit=limit;
        vo_minus=0;
    }

    CreditAccount(DebitAccount &d,double limit) : DebitAccount(d)
    {
        this->limit=limit;
        vo_minus=0;
    }

    CreditAccount(const CreditAccount & other) : DebitAccount(other)
    {
        limit=other.limit;
        vo_minus=other.vo_minus;
    }

    void print() //
    {
        cout<<"Kreditna";
        DebitAccount::print();
        cout<<limit<<" "<<vo_minus<<endl;
    }

    void depostit(double suma)
    {
        if(vo_minus==0)
            saldo+=suma;
        else
        {
            if(vo_minus==suma)
            {
                vo_minus=0;
            }
            else if(vo_minus<suma)
            {
                saldo+=(suma-vo_minus);
                vo_minus=0;
            }
            else
            {
                vo_minus-=suma;
            }
        }
    }

    void podigni(double suma)
    {
        if(saldo>suma)
            DebitAccount::podigni(suma);
        else
        {
            if(suma<limit)
            {
                vo_minus+=(suma-saldo)*(1+kamata);
                saldo=0;
            }
            else
                cout<<"neuspeshno"<<endl;
        }


    }




};

int main()
{
    DebitAccount d("Sandra",123456,1000);
    /*d.print();
    d.depostit(100);
    d.print();
    d.podigni(3000);
    d.print();
    d.podigni(2300);
    d.print();
    cout<<endl;*/
    CreditAccount c(d,3000);
    c.print();
    try{           //treba vo poslebno oti se individualni transakci
        c.podigni(500);
    }
    catch (NemaPari & n)
    {
        n.message();
    }

    c.print();
    c.podigni(1000);
    c.print();
    c.depostit(530);
    c.print();


    return 0;
}

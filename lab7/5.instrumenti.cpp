#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class ZicanInstrument
{
protected:
    char ime[10];
    int br_zici;
    double osnovna_cena;
public:
    ZicanInstrument(char *ime, int br_zici, double osnovna_cena)
    {
        strcpy(this->ime,ime);
        this->br_zici=br_zici;
        this->osnovna_cena=osnovna_cena;
    }

    ZicanInstrument(const ZicanInstrument & other)
    {
        strcpy(this->ime,other.ime);
        this->br_zici=other.br_zici;
        this->osnovna_cena=other.osnovna_cena;
    }

    virtual double cena()
    {
        return osnovna_cena;
    }

    bool operator == (const ZicanInstrument & other)
    {
        return br_zici==other.br_zici;
    }

    friend ostream & operator << (ostream & out,ZicanInstrument &z)
    {
        out<<z.ime<<" "<<z.br_zici<<" ";
        out<<z.cena()<<endl;
        return out;
    }

    int getBrZici() const {
        return br_zici;
    }
};

class Mandolina :public ZicanInstrument
{
    char forma[20];
public:
    Mandolina(char *ime, int br_zici, double osnovna_cena, char *forma) : ZicanInstrument(ime, br_zici, osnovna_cena)
    {
        strcpy(this->forma,forma);
    }

    virtual double cena()
    {
        if(strcmp(forma,"Neapolitan")==0)
            return ZicanInstrument::cena()*1.15;
        else
            return ZicanInstrument::cena();
    }
};

class Violina :public ZicanInstrument
{
    float golemina;
public:
    Violina(char *ime, int br_zici, double osnovna_cena, float golemina) : ZicanInstrument(ime, br_zici, osnovna_cena)
    {
        this->golemina=golemina;
    }

    virtual double cena()
    {
        if(golemina==0.25)
            return ZicanInstrument::cena()*1.10;
        else
            return ZicanInstrument::cena();
    }
};

void pecatiInstrumenti(ZicanInstrument &zi, ZicanInstrument **ins, int n) //vidi so *te
{
    for(int i=0;i<n;i++)
    {
        if(*ins[i]==zi) //
        {
            cout<<*ins[i];
        }
    }
}

int main()
{
    /*ZicanInstrument z("z",2,50);
    Mandolina m("z",2,50,"Neapolitan");
    Violina v("z",2,50,0.25);
    cout<<z.cena()<<endl;
    cout<<m.cena()<<endl;
    cout<<v.cena()<<endl;*/


    int n;
    cin>>n;
    ZicanInstrument **instrumenti=new ZicanInstrument * [n];

    char ime[10];
    int br_zici;
    double osnovna_cena;
    int tip;
    char forma[20];
    float golemina;

    for(int i=0;i<n;i++)
    {
        cin>>tip>>ime>>br_zici>>osnovna_cena;
        if(tip==1)
        {
            cin>>forma;
            instrumenti[i]=new Mandolina(ime,br_zici,osnovna_cena,forma);
        }

        else if(tip==2)
        {
            cin>>golemina;
            instrumenti[i]=new Violina(ime,br_zici,osnovna_cena,golemina);
        }
    }

    ZicanInstrument sporedba("J",5,600);
    pecatiInstrumenti(sporedba,instrumenti,n);

    return 0;
}
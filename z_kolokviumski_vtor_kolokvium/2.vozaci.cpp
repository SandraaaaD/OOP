#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Vozac
{
protected:
    char ime[100];
    int vozrast;
    int br_trki;
    bool veteran;
public:
    Vozac(char *ime="", int vozrast=1, int br_trki=1, bool veteran=1)
    {
        strcpy(this->ime,ime);
        this->vozrast=vozrast;
        this->br_trki=br_trki;
        this->veteran=veteran;
    }

    Vozac(const Vozac &other)
    {
        strcpy(this->ime,other.ime);
        this->vozrast=other.vozrast;
        this->br_trki=other.br_trki;
        this->veteran=other.veteran;
    }

    virtual double zarabotuvacka()=0;
    virtual double danok()=0;

    int operator == (Vozac &other) //ne dava radi const oti
    {
        return zarabotuvacka()==other.zarabotuvacka();
    }

    friend ostream & operator << (ostream & out,const Vozac &v) //ne fajka bez &v oti
    {
        out<<v.ime<<endl;
        out<<v.vozrast<<endl;
        out<<v.br_trki<<endl;
        if(v.veteran)
            out<<"VETERAN"<<endl;
        return out;
    }


};

class Avtomobilist :public Vozac
{
    float cena;
public:
    Avtomobilist(char *ime="", int vozrast=1, int br_trki=1, bool veteran=1, float cena=1) : Vozac(ime, vozrast, br_trki, veteran)
    {
        this->cena=cena;
    }

    virtual double zarabotuvacka()
    {
        return cena/5;
    }

    virtual double danok()
    {
        if(br_trki>10)
            return zarabotuvacka()*0.15;
        else
            return zarabotuvacka()*0.10;
    }
};

class Motociklist :public Vozac
{
    int moknost;
public:
    Motociklist(char *ime="", int vozrast=1, int br_trki=1, bool veteran=1, int moknost=1) : Vozac(ime, vozrast, br_trki, veteran)
    {
        this->moknost=moknost;
    }

    virtual double zarabotuvacka()
    {
        return moknost*20;
    }

    virtual double danok()
    {
        if(veteran)
            return zarabotuvacka()*0.25;
        else
            return zarabotuvacka()*0.20;
    }
};

int soIstaZarabotuvachka(Vozac **vozaci, int n, Vozac *v) //* pred bilo koj objekt oti polimorfistichka abstraktna klasa
{
    int brojac=0;
    for(int i=0;i<n;i++)
    {
        if(*vozaci[i]==*v) //na dvete mesta treba *
            brojac++;
    }
    return brojac;
}

int main() {
    int n, x;
    cin >> n >> x;
    Vozac **v = new Vozac*[n];
    char ime[100];
    int vozrast;
    int trki;
    bool vet;
    for(int i = 0; i < n; ++i) {
        cin >> ime >> vozrast >> trki >> vet;
        if(i < x) {
            float cena_avto;
            cin >> cena_avto;
            v[i] = new Avtomobilist(ime, vozrast, trki, vet, cena_avto);
        } else {
            int mokjnost;
            cin >> mokjnost;
            v[i] = new Motociklist(ime, vozrast, trki, vet, mokjnost);
        }
    }
    cout << "=== DANOK ===" << endl;
    for(int i = 0; i < n; ++i) {
        cout << *v[i];
        cout << v[i]->danok() << endl;
    }
    cin >> ime >> vozrast >> trki >> vet;
    int mokjnost;
    cin >> mokjnost;
    Vozac *vx = new Motociklist(ime, vozrast, trki, vet, mokjnost);
    cout << "=== VOZAC X ===" << endl;
    cout << *vx;
    cout << "=== SO ISTA ZARABOTUVACKA KAKO VOZAC X ===" << endl;
    cout << soIstaZarabotuvachka(v, n, vx);
    for(int i = 0; i < n; ++i) {
        delete v[i];
    }
    delete [] v;
    delete vx;
    return 0;
}
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Ekipa
{
protected:
    char ime[50];
    int porazi;
    int pobedi;
public:
    Ekipa(char *ime=" ", int porazi=1, int pobedi=2)
    {
        strcpy(this->ime,ime);
        this->porazi=porazi;
        this->pobedi=pobedi;
    }

    Ekipa(const Ekipa & other)
    {
        strcpy(ime,other.ime);
        porazi=other.porazi;
        pobedi=other.pobedi;
    }

    void print()
    {
        cout<<ime<<" "<<porazi<<" "<<pobedi<<endl;
    }
};

class FudbalskaEkipa :public Ekipa
{
private:
    int crveni;
    int zholti;
    int neresheni;
public:
    FudbalskaEkipa(char *ime, int porazi, int pobedi, int crveni, int zholti, int neresheni) : Ekipa(ime,porazi,pobedi)
    {
        this->crveni=crveni;
        this->zholti=zholti;
        this->neresheni=neresheni;
    }

    FudbalskaEkipa(Ekipa &e,int crveni, int zholti, int neresheni) : Ekipa(e)
    {
        this->crveni=crveni;
        this->zholti=zholti;
        this->neresheni=neresheni;
    }

    FudbalskaEkipa(const FudbalskaEkipa & other) : Ekipa(other)
    {
        crveni=other.crveni;
        zholti=other.zholti;
        neresheni=other.neresheni;
    }

    int presmetaj_poeni()
    {
        int poeni=0;
        poeni+=pobedi*3;
        poeni+=neresheni*1;
        return poeni;
    }

    void print()
    {
        cout<<"Fudbalska ";
        Ekipa::print();
        cout<<neresheni<<" "<<crveni<<" "<<zholti<<endl;
        cout<<presmetaj_poeni()<<endl;
    }
};

int main()
{
    char ime[15];
    int pob,por,ck,zk,ner;
    cin>>ime>>pob>>por>>ck>>zk>>ner;
    FudbalskaEkipa f1(ime,por,pob,ck,zk,ner);
    f1.print();
    return 0;
}

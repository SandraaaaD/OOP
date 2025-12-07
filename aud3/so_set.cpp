#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;
class Smetka
{
private:
    int broj;
    int sostojba;
public:
    Smetka()
    {
        broj=2;
        sostojba=30000;
    }

    Smetka(int _broj, int _sostojba)
    {
        broj=_broj;
        sostojba=_sostojba;
    }

    Smetka(Smetka &other)
    {
        broj=other.broj;
        sostojba=other.sostojba;
    }

    int get_sostojba()
    {
        return sostojba;
    }

    void set_sostojba(int nova_sostojba)
    {
        sostojba=nova_sostojba;
    }

    void print_smetka()
    {
        cout<<broj<<" "<<sostojba<<endl;
    }

};


class Person
{
    char ime[10];
    char prezime[10];
    int br_smetki;
    Smetka smetka[100];
public:
    Person()
    {
        strcpy(ime,"Sandra");
        strcpy(prezime,"Damcheva");
        br_smetki=2;
    }

    Person(char _ime[],char _prezime[],int _br_smetki,Smetka _smetka[])
    {
        strcpy(ime,_ime);
        strcpy(prezime,_prezime);
        br_smetki=_br_smetki;
        for(int i=0;i<br_smetki;i++)
            smetka[i]=_smetka[i];
    }

    Person(Person &other)
    {
        strcpy(ime,other.ime);
        strcpy(prezime,other.prezime);
        br_smetki=other.br_smetki;
        for(int i=0;i<br_smetki;i++)
            smetka[i]=other.smetka[i];
    }

    void print_choek()
    {
        cout<<ime<<" "<<prezime<<" "<<br_smetki<<" "<<endl;
        for(int i=0;i<br_smetki;i++)
            smetka[i].print_smetka();
    }

    friend void Transakcija(Person &isprajkach, Person &primach,int iznos);


};

void Transakcija(Person &isprajkach, Person &primach,int iznos)
{
    isprajkach.smetka[0].set_sostojba(isprajkach.smetka[0].get_sostojba()-iznos);
    primach.smetka[0].set_sostojba(primach.smetka[0].get_sostojba()+iznos);
}

int main()
{
    Person p[100];
    char ime[10];
    char prezime[10];
    int br_smetki;
    Smetka smetka[100];
    int broj;
    int sostojba;
    int n;
    cin>>n;
    int suma;
    cin>>suma;
    for(int i=0;i<n;i++)
    {
        cin>>ime>>prezime>>br_smetki;
        for(int j=0;j<br_smetki;j++)
        {
            cin>>broj>>sostojba;
            smetka[j]=Smetka(broj,sostojba);
        }
        p[i]=Person(ime,prezime,br_smetki,smetka);
    }

    Transakcija(p[0],p[2],suma);

    for(int i=0;i<n;i++)
    {
        p[i].print_choek();
        cout<<endl;
    }
    return 0;
}





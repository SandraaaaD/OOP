#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Date
{
private:
    int den;
    int mesec;
    int godina;
public:
    Date()
    {
        den=1;
        mesec=1;
        godina=2001;
    }

    Date(int _den,int _mesec,int _godina)
    {
        den=_den;
        mesec=_mesec;
        godina=_godina;
    }

    Date(Date &other)
    {
        den=other.den;
        mesec=other.mesec;
        godina=other.godina;
    }

    void print_datum()
    {
        cout<<setw(2)<<setfill('0')<<den<<"."<<setw(2)<<setfill('0')<<mesec<<"."<<godina<<endl;
    }
};

class Person
{
    char ime[10];
    char prezime[10];
public:
    Person()
    {
        strcpy(ime,"Sandra");
        strcpy(prezime,"Damcheva");
    }

    Person(char _ime[],char _prezime[])
    {
        strcpy(ime,_ime);
        strcpy(prezime,_prezime);
    }

    Person(Person &other)
    {
        strcpy(ime,other.ime);
        strcpy(prezime,other.prezime);
    }

    void print_choek()
    {
        cout<<ime<<" "<<prezime<<endl;
    }
};

class Car
{
    Person sopstvenik;
    Date data_na_kupvanje;
    float cena;
public:
    Car()
    {
        cena=10000;
    }

    Car(Person _sopstvenik, Date _data_na_kupvanje, float _cena)
    {
        sopstvenik=_sopstvenik;
        data_na_kupvanje=_data_na_kupvanje;
        cena=_cena;
    }

    void print_car()
    {
        sopstvenik.print_choek();
        data_na_kupvanje.print_datum();
        cout<<cena<<endl;
    }

    float get_cena()
    {
        return cena;
    }

    void pecati_so_cena(float so_cena)
    {
        if(cena>=so_cena)
            print_car();
    }
};

void print_tochni_koli(Car kola[],int n, float so_cena)
{
    for(int i=0;i<n;i++)
    {
        if(kola[i].get_cena()==so_cena)
            kola[i].print_car();
    }
}

int main()
{
    Car kola[100];
    Person sopstvenik;
    Date data_na_kupvanje;
    float cena;
    char ime[10];
    char prezime[10];
    int den;
    int mesec;
    int godina;
    int n;
    cin>>n;
    float so_cena;
    cin>>so_cena;
    for(int i=0;i<n;i++)
    {
        cin>>ime>>prezime;
        sopstvenik=Person(ime,prezime);
        cin>>den>>mesec>>godina;
        data_na_kupvanje=Date(den,mesec,godina);
        cin>>cena;
        kola[i]=Car(sopstvenik,data_na_kupvanje,cena);
    }

    print_tochni_koli(kola,n,so_cena);
    cout<<endl;

    for(int i=0;i<n;i++)
    {
        kola[i].pecati_so_cena(so_cena);
    }
    return 0;
}



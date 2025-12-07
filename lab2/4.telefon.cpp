#include<iostream>
#include <cstring>
#include <cmath>
using namespace std;

class MobilePhone
{
private:
    char model[50];
    int broj_na_model;
    int godina_izdavanje;
public:
    MobilePhone() //defaulten
    {
        strcpy(model,"Iphone");
        broj_na_model=5;
        godina_izdavanje=2020;
    }

    MobilePhone(char _model[],int _broj_na_model,int _godina_izdavanje) //so argumeti
    {
        strcpy(model,_model);
        broj_na_model=_broj_na_model;
        godina_izdavanje=_godina_izdavanje;
    }

    MobilePhone(MobilePhone &other) //copy
    {
        strcpy(model,other.model);
        broj_na_model=other.broj_na_model;
        godina_izdavanje=other.godina_izdavanje;
    }

    void print_telefon()
    {
        cout<<model<<" "<<broj_na_model<<" "<<godina_izdavanje<<endl;
    }

};

class Owner
{
private:
    char ime[50];
    char prezime[50];
    MobilePhone telefon;

public:

    Owner()
    {
        strcpy(ime,"Sandra");
        strcpy(prezime,"Acevska");
    }

    Owner(char _ime[],char _prezime[],MobilePhone _telefon)
    {
        strcpy(ime,_ime);
        strcpy(prezime,_prezime);
        telefon=_telefon;
    }

    void print_choek()
    {
        cout<<ime<<" "<<prezime<<" has mobile phone ";
        telefon.print_telefon();
    }
};

int main()
{
    Owner o[5];
    char ime[50];
    char prezime[50];
    MobilePhone telefon;
    char model[50];
    int broj_na_model;
    int godina_izdavanje;
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        cin>>ime>>prezime>>model>>broj_na_model>>godina_izdavanje;
        telefon=MobilePhone(model,broj_na_model,godina_izdavanje);
        o[i]=Owner(ime,prezime,telefon);
    }

    for(int i=0;i<n;i++)
    {
        o[i].print_choek();
    }
    return 0;
}

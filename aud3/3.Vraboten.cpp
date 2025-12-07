#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Datum
{
private:
    int den;
    int mesec;
    int godina;
public:
    Datum()
    {
        den=1;
        mesec=1;
        godina=2001;
    }

    Datum(int _den, int _mesec, int _godina)
    {
        den=_den;
        mesec=_mesec;
        godina=_godina;
    }

    Datum(Datum &other)
    {
        den=other.den;
        mesec=other.mesec;
        godina=other.godina;
    }

    void print_datum()
    {
        cout<<setw(2)<<setfill('0')<<den<<"."<<setw(2)<<setfill('0')<<mesec<<"."<<godina<<endl;
    }

    friend int sporedba_na_datumi(Datum d1,Datum d2);
};

int sporedba_na_datumi(Datum d1,Datum d2) //isto dali vnatre ili nadvor samo argumenti razl
{
    if(d1.godina>d2.godina)
        return 1;
    else if(d1.godina<d2.godina)
        return -1;
    else
    {
        if(d1.mesec>d2.mesec)
            return 1;
        else if(d1.mesec<d2.mesec)
            return -1;
        else
        {
            if(d1.den>d2.den)
                return 1;
            else if(d1.den<d2.den)
                return -1;
            else
                return 0;
        }
    }
}

class Vraboten
{
private:
    char ime[50];
    int plata;
    Datum datum_ragjanje;
public:
    Vraboten()
    {
        strcpy(ime,"Risto");
        plata=40000;
    }

    Vraboten(char _ime[],int _plata, Datum _datum_raganje)
    {
        strcpy(ime,_ime);
        plata=_plata;
        datum_ragjanje=_datum_raganje;
    }

    Vraboten(Vraboten &other)
    {
        strcpy(ime,other.ime);
        plata=other.plata;
        datum_ragjanje=other.datum_ragjanje;
    }

    void print_vraboten()
    {
        cout<<ime<<" "<<plata<<" ";
        datum_ragjanje.print_datum();
    }

    friend Vraboten so_najgolema_plata(Vraboten vraboten[],int n); //mozhi i so get metodo za plata vtet
    friend Vraboten najmlad_vraboten(Vraboten vraboten[],int n);
    friend void so_taa_data(Vraboten vraboten[],int n,Datum daden);

};

Vraboten so_najgolema_plata(Vraboten vraboten[],int n) //vrakjanje na vraboten vtet
{
    Vraboten max=vraboten[0];
    int max_plata=vraboten[0].plata; //nemora mozhi i so max.plata dolu
    for(int i=1;i<n;i++)
    {
        if(vraboten[i].plata>max_plata)
        {
            max_plata=vraboten[i].plata;
            max=vraboten[i];
        }
    }
    return max;
}

Vraboten najmlad_vraboten(Vraboten vraboten[],int n)
{
    Vraboten najmlad=vraboten[0];
    Datum najgolem=vraboten[0].datum_ragjanje;
    for(int i=1;i<n;i++)
    {
        if(sporedba_na_datumi(vraboten[i].datum_ragjanje,najgolem)==1)
        {
            najmlad=vraboten[i];
            najgolem=vraboten[i].datum_ragjanje;
        }
    }

    return najmlad;

    /*for(int i=0;i<n;i++)
    {
        if(vraboten[i].datum_ragjanje==najgolem)
    }*/

}

void so_taa_data(Vraboten vraboten[],int n,Datum daden) //ti treba posebna f-ja vtet
{
    for(int i=0;i<n;i++)
    {
        if(sporedba_na_datumi(vraboten[i].datum_ragjanje,daden)==0)
            vraboten[i].print_vraboten();
    }
}

int main()
{
    int n;
    cin>>n;
    Vraboten vraboten[100];
    int den;
    int mesec;
    int godina;
    char ime[50];
    int plata;
    Datum datum_ragjanje;

    cin>>den>>mesec>>godina;
    Datum d(den,mesec,godina);
    for(int i=0;i<n;i++)
    {
        cin>>ime>>plata>>den>>mesec>>godina;
        datum_ragjanje=Datum(den,mesec,godina);
        vraboten[i]=Vraboten(ime,plata,datum_ragjanje);
    }

    so_najgolema_plata(vraboten,n).print_vraboten();
    najmlad_vraboten(vraboten,n).print_vraboten();
    so_taa_data(vraboten,n,d);

    return 0;
}


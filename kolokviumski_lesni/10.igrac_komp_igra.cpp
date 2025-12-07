#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Igrac
{
    char korisnicko_ime[10];
    int nivo;
    int poeni;
public:
    Igrac(char *korisnicko_ime=" ", int nivo=0, int poeni=0)
    {
        strcpy(this->korisnicko_ime,korisnicko_ime);
        this->nivo=nivo;
        this->poeni=poeni;
    }

    Igrac(const Igrac & other)
    {
        strcpy(korisnicko_ime,other.korisnicko_ime);
        nivo=other.nivo;
        poeni=other.poeni;
    }

    void print()
    {
        cout<<korisnicko_ime<<" "<<nivo<<" "<<poeni<<endl;
    }

    int getPoeni() const {
        return poeni;
    }

    const char *getKorisnickoIme() const {
        return korisnicko_ime;
    }

    int getNivo() const {
        return nivo;
    }

    friend int main();
};

class KompjuterskaIgra
{
    char ime[100];
    int br_igraci;
    Igrac igraci[100];

public:
    KompjuterskaIgra()
    {
        strcpy(ime," ");
        br_igraci=0;
    }

    KompjuterskaIgra(char *ime, int br_igraci, Igrac *igraci)
    {
        strcpy(this->ime,ime);
        this->br_igraci=br_igraci;
        for(int i=0;i<this->br_igraci;i++)
            this->igraci[i]=igraci[i];
    }

    friend void najdobarIgrac(KompjuterskaIgra *lista, int n);
    friend int main();
};

void najdobarIgrac(KompjuterskaIgra *lista, int n)
{
    int max_br_igraci=lista[0].br_igraci;
    KompjuterskaIgra max=lista[0];
    for(int i=1;i<n;i++)
    {
        if(lista[i].br_igraci>max_br_igraci)
        {
            max_br_igraci=lista[i].br_igraci;
            max=lista[i];
        }
    }



    int max_osvoeni_poeni=max.igraci[0].getPoeni();
    Igrac max_igrac=max.igraci[0];
    for(int i=1;i<max.br_igraci;i++)
    {
        if(max.igraci[i].getPoeni()>max_osvoeni_poeni)
        {
            max_osvoeni_poeni=max.igraci[i].getPoeni();
            max_igrac=max.igraci[i];
        }

        else if(max.igraci[i].getPoeni()==max_osvoeni_poeni)
        {
            if(max.igraci[i].getNivo()>max_igrac.getNivo())
                max_igrac=max.igraci[i];
        }
    }

    cout<<"Najdobar igrac e igracot so korisnicko ime "<<max_igrac.getKorisnickoIme()<<" koj ja igra igrata "<<max.ime<<endl;
}

int main() {
    int n,m;
    char ime[20];
    cin>>n;
    KompjuterskaIgra poleigri[100];
    for (int i=0; i<n; i++) {
        KompjuterskaIgra nova;
        cin>>nova.ime>>nova.br_igraci;
        Igrac pole[30];
        for (int j=0; j<nova.br_igraci; j++) {
            Igrac nov;
            cin>>nov.korisnicko_ime>>nov.nivo>>nov.poeni;
            nova.igraci[j]=nov;
        }
        poleigri[i]=nova;
    }

    najdobarIgrac(poleigri,n);
    return 0;
}




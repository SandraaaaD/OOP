#include <iostream>
#include <cmath>
using namespace std;

struct Soba
{
    int broj_na_soba;
    bool zafatena_ili_ne;
    int matichen_br_na_gostin;
    int na_kolku_denovi_iznajmena;
    float cena;
};

struct Hotel
{
    char ime[10];
    char lokacija[50];
    int br_sobi;
    Soba soba[100];
    float vkupen_budzet;
    int br_dzvezdi;
};

void read_soba(Soba * soba)
{
    cin>>soba->broj_na_soba>>soba->zafatena_ili_ne;
    if (soba->zafatena_ili_ne==1)
        cin>>soba->matichen_br_na_gostin>>soba->na_kolku_denovi_iznajmena>>soba->cena;
}

void read_hotel(Hotel * hotel)
{
    cin>>hotel->ime>>hotel->lokacija>>hotel->br_sobi;
    for(int i=0;i<hotel->br_sobi;i++)
        read_soba(&hotel->soba[i]);
    cin>>hotel->vkupen_budzet>>hotel->br_dzvezdi;

}

void print_soba(Soba soba)
{
    cout<<soba.broj_na_soba<<" "<<soba.zafatena_ili_ne<<" "<<soba.matichen_br_na_gostin<<" "<<soba.na_kolku_denovi_iznajmena<<" "<<soba.cena<<endl;
}

void print_hotel(Hotel hotel)
{
    cout<<hotel.ime<<" "<<hotel.lokacija<<" "<<hotel.br_sobi<<endl;
    for(int i=0;i<hotel.br_sobi;i++)
        print_soba(hotel.soba[i]);
    cout<<hotel.vkupen_budzet<<" "<<hotel.br_dzvezdi<<endl;
}

int slobodni_sobi(Hotel hotel)
{
    int br_slobodni_sobi=0;
    for(int i=0;i<hotel.br_sobi;i++)
    {
        if(hotel.soba[i].zafatena_ili_ne==0)
            br_slobodni_sobi++;
    }

    return br_slobodni_sobi;
}

void Aranzhman(Hotel hotel)
{
    int brojac_zafateni=0;
    float procent;
    if(hotel.br_dzvezdi>=3)
    {
        for(int i=0;i<hotel.br_sobi;i++)
        {
            if(hotel.soba[i].zafatena_ili_ne==1)
                brojac_zafateni++;
        }
        //procent=(float(brojac_zafateni/hotel.br_sobi))*100;
        procent = (float(brojac_zafateni) / hotel.br_sobi) * 100; //vtet
        //cout<<brojac_zafateni;
        //cout<<procent;
        if(procent>=50)
            print_hotel(hotel);
    }
}

void operator_plus_ednakvo(Hotel hotel[],int n)
{
    int broj_za_zafakjanje;
    cin>>broj_za_zafakjanje;
    int matichen;
    int prestoj;
    cin>>matichen>>prestoj;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<hotel[i].br_sobi;j++)
        {
            if(hotel[i].soba[j].broj_na_soba==broj_za_zafakjanje)
            {
                hotel[i].soba[j].zafatena_ili_ne= true;
                hotel[i].soba[j].matichen_br_na_gostin=matichen;
                hotel[i].soba[j].na_kolku_denovi_iznajmena=prestoj;
            }
        }
    }
}
//isprobaj sega ova
int main()
{
    Hotel hotel[100];
    int n;
    cin>>n;
    char op;
    cin>>op;

    for(int i=0;i<n;i++)
        read_hotel(&hotel[i]);

    for(int i=0;i<n;i++)
        cout<<slobodni_sobi(hotel[i])<<endl;

    for(int i=0;i<n;i++)
        Aranzhman(hotel[i]);

    return 0;
}


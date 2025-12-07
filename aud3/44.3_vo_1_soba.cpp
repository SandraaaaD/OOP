/*#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Masa
{
    int dolzhina;
    int shirina;
public:
    Masa()
    {
        dolzhina=5;
        shirina=10;
    }

    Masa(int _dolzhinaa, int _shirina)
    {
        dolzhina=_dolzhinaa;
        shirina=_shirina;
    }

    Masa(Masa &other)
    {
        dolzhina=other.dolzhina;
        shirina=other.shirina;
    }

    void print_masa()
    {
        cout<<"Masa: "<<dolzhina<<" "<<shirina<<endl;
    }
};

class Soba
{
private:
    Masa masa;
    int dolzhina;
    int shirina;
public:
    Soba()
    {
        dolzhina=5;
        shirina=10;
    }

    Soba(Masa _masa,int _dolzhinaa, int _shirina)
    {
        masa=_masa;
        dolzhina=_dolzhinaa;
        shirina=_shirina;
    }

    Soba(Soba &other)
    {
        masa=other.masa;
        dolzhina=other.dolzhina;
        shirina=other.shirina;
    }

    void print_soba()
    {
        cout<<"Soba: "<<dolzhina<<" "<<shirina;
        masa.print_masa();
    }
};

class Kujka
{
private:
    Soba soba;
    char adresa[100];
public:
    Kujka()
    {
        strcpy(adresa,"Partizanska42");
    }

    Kujka(Soba _soba,char _adresa[])
    {
        soba=_soba;
        strcpy(adresa,_adresa);
    }

    Kujka(Kujka &other)
    {
        soba=other.soba;
        strcpy(adresa,other.adresa);
    }

    void print_kujka()
    {
        cout<<"Kujka: "<<adresa<<" ";
        soba.print_soba();
    }
};

int main()
{
    int dolzhina_masa;
    int shirina_masa;
    cin>>dolzhina_masa>>shirina_masa;
    Masa masa(dolzhina_masa,shirina_masa);
    int dolzhina_soba;
    int shirina_soba;
    cin>>dolzhina_soba>>shirina_soba;
    Soba soba(masa,dolzhina_soba,shirina_soba);
    char adresa[100];
    cin>>adresa;
    Kujka kujka(soba,adresa);
    kujka.print_kujka();
    return 0;
}*/
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Masa
{
    int dolzhina;
    int shirina;
public:
    Masa()
    {
        dolzhina=5;
        shirina=10;
    }

    Masa(int _dolzhinaa, int _shirina)
    {
        dolzhina=_dolzhinaa;
        shirina=_shirina;
    }

    Masa(Masa &other)
    {
        dolzhina=other.dolzhina;
        shirina=other.shirina;
    }

    void print_masa()
    {
        cout<<"Masa: "<<dolzhina<<" "<<shirina<<endl;
    }
};

class Soba
{
private:
    Masa masa;
    int dolzhina;
    int shirina;
public:
    Soba()
    {
        dolzhina=5;
        shirina=10;
    }

    Soba(Masa _masa,int _dolzhinaa, int _shirina)
    {
        masa=_masa;
        dolzhina=_dolzhinaa;
        shirina=_shirina;
    }

    Soba(Soba &other)
    {
        masa=other.masa;
        dolzhina=other.dolzhina;
        shirina=other.shirina;
    }

    void print_soba()
    {
        cout<<"Soba: "<<dolzhina<<" "<<shirina;
        masa.print_masa();
    }
};

class Kujka
{
private:
    Soba soba[20];
    char adresa[100];
public:
    Kujka()
    {
        strcpy(adresa,"Partizanska42");
    }

    Kujka(Soba _soba[],char _adresa[])
    {
        for(int i=0;i<3;i++)
        {
            soba[i]=_soba[i];
        }

        strcpy(adresa,_adresa);
    }

    Kujka(Kujka &other)
    {
        for(int i=0;i<3;i++)
            soba[i]=other.soba[i];
        strcpy(adresa,other.adresa);
    }

    void print_kujka()
    {
        cout<<"Kujka: "<<adresa<<" ";
        for(int i=0;i<3;i++)
            soba[i].print_soba();
    }
};

int main()
{
    int dolzhina_masa;
    int shirina_masa;
    cin>>dolzhina_masa>>shirina_masa;
    Masa masa(dolzhina_masa,shirina_masa);
    int dolzhina_soba;
    int shirina_soba;
    cin>>dolzhina_soba>>shirina_soba;
    Soba soba(masa,dolzhina_soba,shirina_soba);
    char adresa[100];
    cin>>adresa;
    for(int i=0;i<3;i++)
    {

    }
    Kujka kujka(soba,adresa);
    kujka.print_kujka();
    return 0;
}


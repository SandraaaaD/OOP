#include<iostream> //probaj doma so debagiranje iako znajsh
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Potpishuvach
{
private:
    char ime[50];
    char prezime[50];
    char matichen[15];
public:
    Potpishuvach()
    {
        strcpy(ime,"Sandra");
        strcpy(prezime,"Damcheva");
        strcpy(matichen,"0109004415002");
    }

    Potpishuvach(char _ime[],char _prezime[],char _matichen[])
    {
        strcpy(ime,_ime);
        strcpy(prezime,_prezime);
        strcpy(matichen,_matichen);
    }

    Potpishuvach(Potpishuvach &other)
    {
        strcpy(ime,other.ime);
        strcpy(prezime,other.prezime);
        strcpy(matichen,other.matichen);
    }

    void print_potpishuvach()
    {
        cout<<ime<<" "<<prezime<<" "<<matichen<<endl;
    }

    bool dali_postojat_isti_potpishuvachi(Potpishuvach other)
    {
        return strcmp(ime,other.ime)==0 && strcmp(prezime,other.prezime)==0 && strcmp(matichen,other.matichen)==0;
    }
};

class Dogovor
{
private:
    int broj;
    char kategorija[50];
    Potpishuvach potpishuvach[3];
public:
    Dogovor()
    {
        broj=5;
        strcpy(kategorija,"zemjishte");
    }

    Dogovor(int _broj, char _kategorija[],Potpishuvach _potpishuvach[])
    {
        broj=_broj;
        strcpy(kategorija,_kategorija);
        for(int i=0;i<3;i++)
        {
            potpishuvach[i]=_potpishuvach[i];
        }
    }

    bool dali_postojat_isti_potpishuvachi_kraj()
    {
        bool t= false;
        for(int i=0;i<3;i++)
        {
            for(int j=i+1;j<3;j++)
            {
                if(potpishuvach[i].dali_postojat_isti_potpishuvachi(potpishuvach[j]))
                {
                    t= true;
                }
            }
        }
        return t;
    }

    void print_dogovor()
    {
        cout<<broj<<" "<<kategorija<<" ";
        for(int i=0;i<3;i++)
            potpishuvach[i].print_potpishuvach();
    }
};

int main()
{
    int broj;
    char kategorija[50];
    Potpishuvach potpishuvach[3];
    cin>>broj>>kategorija;
    char ime[50];
    char prezime[50];
    char matichen[15];
    for(int i=0;i<3;i++)
    {
        cin>>ime>>prezime>>matichen;
        potpishuvach[i]=Potpishuvach(ime,prezime,matichen);
    }


    Dogovor d(broj,kategorija,potpishuvach);

    d.print_dogovor();
    if(d.dali_postojat_isti_potpishuvachi_kraj())
        cout<<"da";
    else
        cout<<"ne";
    return 0;
}


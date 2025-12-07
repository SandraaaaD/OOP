#include <iostream>
#include <cstring>
using namespace std;

class Film
{
private:
    char ime[50];
    char rezhiser[50];
    char zhanr[50];
    int godina;
public:
    Film(char _ime[50]="Jorgovani",char _rezhiser[50]="Ile Ristich",char _zhanr[50]="Komedija",int _godina=2024)
    {
        strcpy(ime,_ime);
        strcpy(rezhiser,_rezhiser);
        strcpy(zhanr,_zhanr);
        godina=_godina;
    }

    void print()
    {
        cout<<ime<<" "<<rezhiser<<" "<<zhanr<<" "<<godina<<endl;
    }

    int getGodina()
    {
        return godina;
    }
};

void print_tochni(Film film[],int n,int godina_za_proverka)
{
    for(int i=0;i<n;i++)
    {
        if(film[i].getGodina()==godina_za_proverka)
            film[i].print();
    }
}

int main()
{
    Film film[100];

    char ime[50];
    char rezhiser[50];
    char zhanr[50];
    int godina;

    int n;
    cin>>n;

    int godina_za_proverka;
    cin>>godina_za_proverka;

    for(int i=0;i<n;i++)
    {
        cin>>ime>>rezhiser>>zhanr>>godina;
        film[i]=Film(ime,rezhiser,zhanr,godina);
    }

    print_tochni(film,n,godina_za_proverka);
    return 0;
}
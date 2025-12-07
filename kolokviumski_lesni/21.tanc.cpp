#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Tanc
{
    char ime[100];
    char poteklo[100];

public:
    Tanc(char *ime=" ", char *poteklo=" ")
    {
        strcpy(this->ime,ime);
        strcpy(this->poteklo,poteklo);
    }

    void print_tanc()
    {
        cout<<ime<<endl;
    }

    const char *getPoteklo() const {
        return poteklo;
    }

    friend int main();
};

class Tancer
{
    char ime[100];
    char prezime[100];
    Tanc tanci[5];
public:
    Tancer()
    {
        strcpy(ime," ");
        strcpy(prezime," ");
    }

    Tancer(char *ime, char *prezime, Tanc *tanci)
    {
        strcpy(this->ime,ime);
        strcpy(this->prezime,prezime);
        for(int i=0;i<5;i++)
            this->tanci[i]=tanci[i];
    }

    friend void tancuvanje(Tancer *t, int n, char *zemja);
    friend int main();



};
void tancuvanje(Tancer *t, int n, char *zemja)
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<5;j++)
        {
            if(strcmp(t[i].tanci[j].getPoteklo(),zemja)==0)
            {
                cout<<t[i].ime<<" "<<t[i].prezime<<" ";
                t[i].tanci[j].print_tanc();
                break;
            }

        }
    }
}

int main()
{
    int i, j, n;
    char zemja[15];
    Tancer tanceri[5];
    cin >> n;
    for(i = 0; i < n; i++){
        cin >> tanceri[i].ime;
        cin >> tanceri[i].prezime;
        for(j = 0; j < 3; j++){
            cin >> tanceri[i].tanci[j].ime;
            cin >> tanceri[i].tanci[j].poteklo;
        }
    }
    cin >> zemja;
    tancuvanje(tanceri, n, zemja);
    return 0;
}

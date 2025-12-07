#include<iostream>
#include <cstring>
#include <cmath>
using namespace std;

class Kniga
{
    char ime[50];
    char avtor[50];
    int godina;

    Kniga()
    {
        strcpy(ime,"Jprgovani");
        strcpy(avtor,"Sandra");
        godina=2020;
    }
public:
    Kniga(char _ime[],char _avtor[],int _godina)
    {
        strcpy(ime,_ime);
        strcpy(avtor,_avtor);
        godina=_godina;
    }

    int get_godina()
    {
        return godina;
    }

    void print_godina()
    {
        cout<<ime<<" "<<avtor<<" "<<godina<<endl;
    }

};

void sort(Kniga k[],int n)
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n-1-i;j++)
        {
            if(k[j].get_godina()>k[j+1].get_godina())
                swap(k[j],k[j+1]);
        }
    }
}
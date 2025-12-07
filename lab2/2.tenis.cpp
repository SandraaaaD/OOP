#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Teniser
{
private:
    char ime[50];
    int br_natprevari;
    bool pobedeni[100];
public:
    Teniser()
    {
        strcpy(ime,"Sandra");
        br_natprevari=3;
        for(int i=0;i<br_natprevari;i++)
        {
            pobedeni[i]= false;
        }
    }

    Teniser(char _ime[],int _br_natprevari, bool _pobedeni[])
    {
        strcpy(ime,_ime);
        br_natprevari=_br_natprevari;
        for(int i=0;i<br_natprevari;i++)
        {
            pobedeni[i]= _pobedeni[i];
        }
    }

    Teniser(Teniser &other)
    {
        strcpy(ime,other.ime);
        br_natprevari=other.br_natprevari;
        for(int i=0;i<br_natprevari;i++)
        {
            pobedeni[i]= other.pobedeni[i];
        }
    }

    float procent()
    {
        float kraj=0;
        for(int i=0;i<br_natprevari;i++)
        {
            if(pobedeni[i])
                kraj+=1;
        }
        return kraj/float(br_natprevari)*100;
    }

    void print_teniser()
    {
        if(procent()>50) //mozhi i dolu seedno
        {
            cout<<ime<<" "<<br_natprevari<<" ";
            for(int i=0;i<br_natprevari;i++)
            {
                cout<<pobedeni[i]<<" ";
            }
            cout<<procent()<<endl;
        }

    }
};

int main()
{
    Teniser teniser[100];
    char ime[50];
    int br_natprevari;
    bool pobedeni[100];
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        cin>>ime>>br_natprevari;
        for(int j=0;j<br_natprevari;j++)
        {
            cin>>pobedeni[j];
        }
        teniser[i]=Teniser(ime,br_natprevari,pobedeni);
    }

    for(int i=0;i<n;i++)
    {
        teniser[i].print_teniser();
    }
    return 0;
}
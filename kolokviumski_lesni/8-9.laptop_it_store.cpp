#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Laptop
{
    char firma[100];
    float inchi;
    bool touch;
    int cena;
public:
    Laptop(char *firma=" ", float inchi=0.0, bool touch=0, int cena=0)
    {
        strcpy(this->firma,firma);
        this->inchi=inchi;
        this->touch= touch;
        this->cena=cena;
    }

    Laptop(const Laptop &other)
    {
        strcpy(firma,other.firma);
        inchi=other.inchi;
        touch=other.touch;
        cena=other.cena;
    }

    void print()
    {
        cout<<firma<<" "<<inchi<<" "<<cena<<endl;
    }

    int getCena() const {
        return cena;
    }

    bool isTouch() const {
        return touch;
    }


};

class ITStore
{
    char ime[100];
    char lokacija[100];
    Laptop laptopi[100];
    int br_laptopi;
public:
    ITStore()
    {
        strcpy(ime," ");
        strcpy(lokacija," ");
        br_laptopi=0;
    }

    ITStore(char *ime, char *lokacija, Laptop *laptopi, int br_laptopi)
    {
        strcpy(this->ime,ime);
        strcpy(this->lokacija,lokacija);
        this->br_laptopi=br_laptopi;
        for(int i=0;i<br_laptopi;i++)
            this->laptopi[i]=laptopi[i];
    }

    void sort()
    {
        for(int i=0;i<br_laptopi;i++)
        {
            for(int j=0;j<br_laptopi-1-i;j++)
            {
                if(laptopi[j].getCena()>laptopi[j+1].getCena())
                    swap(laptopi[j],laptopi[j+1]);
            }
        }
    }
    void print()
    {
        sort();
        cout<<ime<<" "<<lokacija<<endl;
        for(int i=0;i<br_laptopi;i++)
            laptopi[i].print();
    }

    int getBrLaptopi() const {
        return br_laptopi;
    }

    Laptop get_laptop(int i)
    {
        return laptopi[i];
    }




    friend void najeftina_ponuda(ITStore stores[],int n);
};

void najeftina_ponuda(ITStore stores[],int n)
{
    int cena_najeftin_komp=100000;
    ITStore tochen;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<stores[i].getBrLaptopi();j++)
        {
            if(stores[i].get_laptop(j).getCena()<cena_najeftin_komp && stores[i].get_laptop(j).isTouch()==1)
            {
                cena_najeftin_komp=stores[i].get_laptop(j).getCena();
                tochen=stores[i];
            }
        }
    }

    cout<<tochen.ime<<" "<<tochen.lokacija<<endl;
}

int main() {
    ITStore s[100];
    int n;
    cin>>n;
    char firma[100];
    float inchi;
    bool touch;
    int cena;
    char ime[100];
    char lokacija[100];
    Laptop laptopi[100];
    int br_laptopi;
    for(int i=0;i<n;i++)
    {
        cin>>ime>>lokacija>>br_laptopi;
        for(int j=0;j<br_laptopi;j++)
        {
            cin>>firma>>inchi>>touch>>cena;
            laptopi[j]=Laptop(firma,inchi,touch,cena);
        }
        s[i]=ITStore(ime,lokacija,laptopi,br_laptopi);
    }


    for(int i=0;i<n;i++)
    {
        s[i].print();
    }

    najeftina_ponuda(s, n);

    return 0;
}
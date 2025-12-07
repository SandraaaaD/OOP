#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Proizvod
{
    char kod[100];
    int cena;
    int br_dostapni;

public:
    Proizvod(char *kod=" ", int cena=0, int br_dostapni=0)
    {
        strcpy(this->kod,kod);
        this->cena=cena;
        this->br_dostapni=br_dostapni;
    }

    Proizvod(const Proizvod & other)
    {
        strcpy(kod,other.kod);
        cena=other.cena;
        br_dostapni=other.br_dostapni;
    }

    void setBrDostapni(int brDostapni) {
        br_dostapni = brDostapni;
    }

    const char *getKod() const {
        return kod;
    }

    int getBrDostapni() const {
        return br_dostapni;
    }

    int getCena() const {
        return cena;
    }

    void print()
    {
        cout<<kod<<" "<<cena<<" "<<br_dostapni<<" "<<cena*br_dostapni;
    }
};

class Narachka
{
    char ime[100];
    Proizvod proizvodi[11];
    int br_na_proizvodite[11];
    int br_proizvodi;
public:
    Narachka()
    {
        strcpy(ime," ");
        br_proizvodi=0;
    }

    Narachka(char *ime, Proizvod *proizvodi, int *br_na_proizvodite, int br_proizvodi)
    {
        strcpy(this->ime,ime);
        this->br_proizvodi=br_proizvodi;
        for(int i=0;i<this->br_proizvodi;i++)
            this->proizvodi[i]=proizvodi[i];
        for(int i=0;i<this->br_proizvodi;i++)
            this->br_na_proizvodite[i]=br_na_proizvodite[i];
    }

    friend void pecatiFaktura(Narachka n);
    friend int main();

};

void pecatiFaktura(Narachka n)
{


    cout<<"Faktura za: "<<n.ime<<endl;

    bool ima=true;
    for(int i=0;i<n.br_proizvodi;i++)
    {
        if(n.proizvodi[i].getBrDostapni()>n.br_na_proizvodite[i])
        {
            ima= false;
            cout<<"Fakturata ne moze da se izgotvi."<<endl;
            break;
        }
    }

    if(ima)
    {
        for(int i=0;i<n.br_proizvodi;i++)
        {
            for(int j=0;j<n.br_proizvodi-1-i;j++)
            {
                if(n.proizvodi[j].getKod()>n.proizvodi[j+1].getKod())
                {
                    swap(n.proizvodi[j],n.proizvodi[j+1]);
                    swap(n.br_na_proizvodite[j],n.br_na_proizvodite[j+1]);
                }
            }
        }

        int vk_suma=0;
        for(int i=0;i<n.br_proizvodi;i++)
        {

            int vk_proizvod=n.br_na_proizvodite[i]*n.proizvodi[i].getCena();
            cout<<n.proizvodi[i].getKod()<<" "<<n.proizvodi[i].getCena()<<" "<<n.br_na_proizvodite[i]<<" "<<vk_proizvod<<endl;
            n.proizvodi[i].setBrDostapni(n.proizvodi[i].getBrDostapni()-n.br_na_proizvodite[i]);
            vk_suma+=vk_proizvod;
        }
        cout<<"Vkupnata suma na fakturata e "<<vk_suma<<endl;
    }
}


int main() {

    Narachka narachka;
    char kod[100];
    int cena;
    int br_dostapni;
    char ime[100];
    Proizvod proizvodi[11];
    int br_na_proizvodite[11];
    int br_proizvodi;

    cin>>ime;
    cin>>br_proizvodi;

    int i;
    //за секој од нарачаните производи се внесуваат информации
    for (i = 0; i < narachka.br_proizvodi; ++i) {
        cin>>kod>>cena>>br_dostapni;
        proizvodi[i]=Proizvod(kod,cena,br_dostapni);
    }
    //за секој производ се внесува колку такви производи се порачани во нарачката
    int j;
    for (j = 0; j < narachka.br_proizvodi; ++j) {
        cin>>br_na_proizvodite[j];
    }
    narachka=Narachka(ime,proizvodi,br_na_proizvodite,br_proizvodi);
    pecatiFaktura(narachka);
    return 0;
}
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Vozenje
{
    char ime[100];
    int traenje;
    float cena;
    bool daliPopust;
public:
    Vozenje(char *ime=" ", int vremetraenje=0, float cena=0.00, bool daliPopust=1)
    {
        strcpy(this->ime,ime);
        this->traenje=vremetraenje;
        this->cena=cena;
        this->daliPopust=daliPopust;
    }

    Vozenje(const Vozenje & other)
    {
        strcpy(ime,other.ime);
        traenje=other.traenje;
        cena=other.cena;
        daliPopust=other.daliPopust;
    }

    void print()
    {
        cout<<ime<<" "<<traenje<<" "<<std::fixed<<setprecision(2)<<cena<<endl; //nesh dr beshe ne samo fixed
    }

    bool isStudenskiPopust() const {
        return daliPopust;
    }

    int getVremetraenje() const {
        return traenje;
    }

    friend int main();


};

class ZabavenPark
{
    char ime[100];
    char lokacija[100];
    Vozenje niza[100];
    int n;
public:
    ZabavenPark()
    {
        strcpy(ime," ");
        strcpy(lokacija," ");
        n=0;
    }

    ZabavenPark(char *ime, char *lokacija, Vozenje *vozenja, int n)
    {
        strcpy(this->ime,ime);
        strcpy(this->lokacija,lokacija);
        this->n=n;
        for(int i=0;i<n;i++)
            this->niza[i]=vozenja[i];
    }

    /*ZabavenPark(const ZabavenPark & other) //nemora
    {
        strcpy(ime,other.ime);
        strcpy(lokacija,other.lokacija);
        br_vozenja=other.br_vozenja;
        for(int i=0;i<br_vozenja;i++)
            vozenja[i]=other.vozenja[i];
    }*/

    void pecati()
    {
        cout<<ime<<" "<<lokacija<<endl;
        for(int i=0;i<n;i++)
            niza[i].print();
    }

    int getBrVozenja() const {
        return n;
    }

    Vozenje getVozenja(int i)
    {
        return niza[i];
    }

    char *imee()
    {
        return ime;
    }



    friend void najdobar_park(ZabavenPark *zabavenpark,int n);
    friend void pecati(ZabavenPark *zabavenpark,int n);
    friend int main();
};

void pecati(ZabavenPark *zabavenpark,int n)
{
    for(int i=0;i<n;i++)
    {
        cout<<zabavenpark[i].ime<<" "<<zabavenpark[i].lokacija<<endl;
        for(int j=0;j<zabavenpark[i].n;j++)
            zabavenpark[i].niza[j].print();
    }
}

void najdobar_park(ZabavenPark *zabavenpark,int n)
{
    int max=0;
    ZabavenPark maxi;
    for(int i=0;i<n;i++)
    {
        int vozenja_so_stud_popust=0;
        for(int j=0;j<zabavenpark[i].getBrVozenja();j++)
        {
            if(zabavenpark[i].niza[j].isStudenskiPopust()==1)
                vozenja_so_stud_popust++;
        }
        if(vozenja_so_stud_popust>max)
        {
            max=vozenja_so_stud_popust;
            maxi=zabavenpark[i];
        }
        else if(vozenja_so_stud_popust==max)
        {
            int zbir_vozenja_i=0;
            int zbir_vozenja_maxi=0;
            for(int j=0;j<zabavenpark[i].getBrVozenja();j++)
            {
                zbir_vozenja_i+=zabavenpark[i].niza[j].getVremetraenje();
            }

            for(int j=0;j<maxi.getBrVozenja();j++)
            {
                zbir_vozenja_maxi+=maxi.niza[j].getVremetraenje();
            }

            if(zbir_vozenja_i>zbir_vozenja_maxi)
                maxi=zabavenpark[i];
        }
    }
    cout<<"Najdobar park: "<<maxi.ime<<" "<<maxi.lokacija<<endl;
}

int main()
{
    int i, j, n, broj;
    //kreiraj niza od maksimum 100 zabavni parkovi
    ZabavenPark ff[100];
    scanf("%d", &n);
    //citanje na podatocite
    for (i = 0; i < n; i++){
        //ime na festivalot
        scanf("%s", ff[i].ime);
        //mesto
        scanf("%s", ff[i].lokacija);
        //broj na filmovi
        scanf("%d", &ff[i].n);

        for (j = 0; j < ff[i].n; j++){
            scanf("%s", ff[i].niza[j].ime);  			/* Ime na filmot */
            scanf("%d", &ff[i].niza[j].traenje); 		/* Vremetraenje   */
            scanf("%f", &ff[i].niza[j].cena); 	/* Cena */
            scanf("%d", &ff[i].niza[j].daliPopust);	/* Popust */

        }


    }
    pecati(ff,n);
    najdobar_park(ff,n);

    return 0;
}
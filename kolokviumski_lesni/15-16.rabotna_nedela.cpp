#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class RabotnaNedela
{
    int br_rabotni_casovi_dnevno[5];
    int br_na_nedelata;
public:
    RabotnaNedela()
    {
        br_na_nedelata=0;
    }

    RabotnaNedela(int br_rabotni_casovi_dnevno[],int br_na_nedelata)
    {
        this->br_na_nedelata=br_na_nedelata;
        for(int i=0;i<5;i++)
            this->br_rabotni_casovi_dnevno[i]=br_rabotni_casovi_dnevno[i];
    }

    RabotnaNedela(const RabotnaNedela & other)
    {
        br_na_nedelata=other.br_na_nedelata;
        for(int i=0;i<5;i++)
            br_rabotni_casovi_dnevno[i]=other.br_rabotni_casovi_dnevno[i];
    }

    int get_casovi_dnevno(int i)
    {
        return br_rabotni_casovi_dnevno[i];
    }

    int getBrNaNedelata() const {
        return br_na_nedelata;
    }

    friend int main();

};


class Rabotnik
{
    char ime[100];
    int br_rabotni_nedeli;
    RabotnaNedela rabotni_nedeli[4];

public:

    Rabotnik()
    {
        strcpy(ime," ");
        br_rabotni_nedeli=0;
    }
    Rabotnik(char ime[],int br_rabotni_nedeli,RabotnaNedela rabotni_nedeli[])
    {
        strcpy(this->ime,ime);
        this->br_rabotni_nedeli=br_rabotni_nedeli;
        for(int i=0;i<br_rabotni_nedeli;i++)
            this->rabotni_nedeli[i]=rabotni_nedeli[i];
    }

    friend int maxNedela(Rabotnik *r);
    friend int main();

    const char *getIme() const;

    int getBrRabotniNedeli() const;


    /*int rabotni_casa_nedelno()
    {
        int vk_casa_nedelno[100];
        int vk_counter=0;
        for(int i=0;i<br_rabotni_nedeli;i++)
        {
            int casa=0;
            for(int j=0;j<5;j++)
            {
                casa+=rabotni_nedeli[i].get_casovi_dnevno(j);
            }
            vk_casa_nedelno[vk_counter++]=casa;
        }
        return vk_casa_nedelno;
    }*/



    /*int vk_za_site_nedeli()
    {
        //int *niza; //shoe so pintero
        //niza=rabotni_casa_nedelno();
        int suma=0;
        for(int i=0;i<br_rabotni_nedeli;i++)
        {
            suma+=rabotni_casa_nedelno()[i];
        }
        return suma;
    }*/

    friend void table(Rabotnik *r, int n);



};

int maxNedela(Rabotnik *r) //vidi so * shoe rab
{
    int max_casovi=0;
    RabotnaNedela max_nedela;
    for(int i=0;i<r->br_rabotni_nedeli;i++)
    {
        int casovi=0;
        for(int j=0;j<5;j++)
        {
            casovi+=r->rabotni_nedeli[i].get_casovi_dnevno(j);
        }

        if(casovi>max_casovi)
        {
            max_casovi=casovi;
            max_nedela=r->rabotni_nedeli[i];
        }
    }
    return max_nedela.getBrNaNedelata();
}

const char *Rabotnik::getIme() const {
    return ime;
}

int Rabotnik::getBrRabotniNedeli() const {
    return br_rabotni_nedeli;
}

void table(Rabotnik *r, int n)
{

    for (int i = 0; i < n; i++)
    {
        int suma_vk=0,suma_rabotna_nedela;
        cout<<r[i].ime<<" ";
        for(int j=0;j<r[i].getBrRabotniNedeli();j++)
        {
            suma_rabotna_nedela=0;
            for(int k=0;k<5;k++)
            {
                suma_rabotna_nedela+=r[i].rabotni_nedeli[j].get_casovi_dnevno(k);
            }
            cout<<suma_rabotna_nedela<<" ";
            suma_vk+=suma_rabotna_nedela;
        }
        cout<<suma_vk<<endl;
    }
}

/*int main() {
    int n;
    scanf("%d", &n);
    Rabotnik rabotnici[n];
    int i;
    for (i = 0; i < n; ++i) {
        scanf("%s", rabotnici[i].ime);
        int j;
        for (j = 0; j < rabotnici[i].br_rabotni_nedeli; ++j) {
            int k;
            for (k = 0; k < 5; ++k) {
                cout<<rabotnici[i].rabotni_nedeli[j].get_casovi_dnevno(k);
            }

        }
    }
    printf("TABLE\n");
    table(rabotnici, n);
    printf("MAX NEDELA NA RABOTNIK: %s\n", rabotnici[n / 2].ime);
    printf("%d\n", maxNedela(&rabotnici[n / 2]));
    return 0;
}*/

int main()
{
    Rabotnik r[100];
    int n;
    cin>>n;
    int br_rabotni_casovi_dnevno[5];
    int br_na_nedelata;
    char ime[100];
    int br_rabotni_nedeli;
    RabotnaNedela rabotni_nedeli[4];
    for(int i=0;i<n;i++)
    {
        cin>>ime>>br_rabotni_nedeli;
        for(int j=0;j<br_rabotni_nedeli;j++)
        {
            cin>>br_na_nedelata;
            for(int k=0;k<5;k++)
                cin>>br_rabotni_casovi_dnevno[k];
            rabotni_nedeli[i]=RabotnaNedela(br_rabotni_casovi_dnevno,br_na_nedelata);
        }
        r[i]=Rabotnik(ime,br_rabotni_nedeli,rabotni_nedeli);
    }
    table(r,n);
    return 0;
}
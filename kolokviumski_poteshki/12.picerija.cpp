#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Pica
{
    char ime[15];
    int cena;
    char* sostojki;
    int namaluvanje; //ne 0 , da 1
public:
    Pica(char ime[]="Kapricioza",int cena=200,char* sostojki = " ",int namaluvanje=0)
    {
        strcpy(this->ime,ime);
        this->cena=cena;
        this->sostojki=new char[strlen(sostojki)+1];
        strcpy(this->sostojki,sostojki);
        this->namaluvanje=namaluvanje;
    }

    Pica(const Pica &other)
    {
        strcpy(this->ime,other.ime);
        this->cena=other.cena;
        this->sostojki=new char[strlen(other.sostojki)+1];
        strcpy(this->sostojki,other.sostojki);
        this->namaluvanje=other.namaluvanje;
    }

    Pica & operator = (const Pica &other)
    {
        if(this!=&other)
        {
            delete [] sostojki;
            strcpy(this->ime,other.ime);
            this->cena=other.cena;
            this->sostojki=new char[strlen(other.sostojki)+1];
            strcpy(this->sostojki,other.sostojki);
            this->namaluvanje=other.namaluvanje;
        }
        return *this;
    }

    ~Pica()
    {
        delete[] sostojki;
    }

    friend istream & operator >> (istream & in,Pica &pica)
    {
        in>>pica.ime>>pica.cena>>pica.sostojki>>pica.namaluvanje;
        return in;
    }

    friend ostream & operator << (ostream & out,const Pica pica)
    {
        out<<pica.ime<<" "<<pica.cena<<" "<<pica.sostojki<<" "<<pica.namaluvanje<<endl;
        return out;
    }

    void pecati(){
        cout << ime << " - " << sostojki << ", " << cena;
    }

    bool istiSe(Pica p){
        return (strcmp(sostojki, p.sostojki) == 0);
    }
    int getNamaluvanje(){
        return namaluvanje;
    }
    int getCena(){
        return cena;
    }
};

class Picerija
{
    char ime[10];
    Pica *pici;
    int broj_na_pici;
public:
    Picerija(char ime[]="Metro",int broj_na_pici=0)
    {
        strcpy(this->ime,ime);
        this->broj_na_pici=broj_na_pici;
        pici=new Pica[broj_na_pici];

        /*for(int i=0;i<broj_na_pici;i++)
        {
            this->pici[i]=pici[i];
        }*/
    }



    Picerija(const Picerija & other)
    {
        strcpy(ime,other.ime);
        broj_na_pici=other.broj_na_pici;
        pici=new Pica[broj_na_pici]; //other.
        for(int i=0;i<broj_na_pici;i++)
        {
            this->pici[i]=other.pici[i]; //tuka cel problem
        }
    }

    Picerija & operator =(const Picerija & other)
    {
        if(this!=&other)
        {
            delete [] pici;
            strcpy(this->ime,other.ime);
            this->broj_na_pici=other.broj_na_pici;
            pici=new Pica[other.broj_na_pici];
            for(int i=0;i<broj_na_pici;i++)
            {
                this->pici[i]=other.pici[i]; //
            }
        }
        return *this;
    }

    ~Picerija() {
        delete[] pici;
    }

    friend ostream & operator << (ostream & out,const Picerija picerija)
    {
        out<<picerija.ime<<" "<<picerija.broj_na_pici<<endl;
        for(int i=0;i<picerija.broj_na_pici;i++)
        {
            out<<picerija.pici[i]<<endl;
        }
        return out;
    }

    Picerija & operator += (Pica & pica)
    {
        bool imaIsta = false;
        for (int i = 0; i < broj_na_pici; i++)
            if (pici[i].istiSe(pica))
                imaIsta = true;
        if (!imaIsta)
        {
            Pica *temp=new Pica[broj_na_pici+1];
            for(int i=0;i<broj_na_pici;i++)
            {
                temp[i]=pici[i];
            }

            //temp[broj_na_pici++] = pica; //mozhi i vaka


            delete [] pici;
            pici=temp;

            pici[broj_na_pici]=pica;
            broj_na_pici++;
        }
        return *this;
    }

    const char* getIme(){
        return ime;
    }
    void setIme(const char* ime){
        strncpy(this->ime, ime, 14);
        this->ime[14] = 0;
    }

    void piciNaPromocija()
    {
        float nova_cena;
        for(int i=0;i<broj_na_pici;i++)
        {
            if(pici[i].getNamaluvanje()!=0)
            {
                pici[i].pecati();
                nova_cena=pici[i].getCena()-(pici[i].getCena()*pici[i].getNamaluvanje()/100);
                cout<<" "<<nova_cena<<endl;
            }
        }
    }
};

int main()
{
    Pica p;
    cin>>p;
    cout<<p;

    Picerija picerija;
    cout<<picerija;

    picerija+=p;
    cout<<picerija;

    return 0;
}

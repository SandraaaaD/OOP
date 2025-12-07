#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Ucesnik
{
    char *ime;
    bool pol;
    int vozrast;
public:
    Ucesnik(char *ime="Sandra", bool pol="mashki", int vozrast=15)
    {
        this->ime=new char[strlen(ime)+1];
        strcpy(this->ime,ime);
        this->pol=pol;
        this->vozrast=vozrast;
    }

    Ucesnik(const Ucesnik & other)
    {
        this->ime=new char[strlen(other.ime)+1];
        strcpy(this->ime,other.ime);
        this->pol=other.pol;
        this->vozrast=other.vozrast;
    }

    Ucesnik & operator = (const Ucesnik & other)
    {
        if(this!=&other)
        {
            delete [] ime;
            this->ime=new char[strlen(other.ime)+1];
            strcpy(this->ime,other.ime);
            this->pol=other.pol;
            this->vozrast=other.vozrast;
        }
        return *this;
    }

    ~Ucesnik()
    {
        delete [] ime;
    }

    friend istream & operator >> (istream & in,Ucesnik & ucesnik)
    {
        return in>>ucesnik.ime>>ucesnik.pol>>ucesnik.vozrast;
    }

    friend ostream & operator << (ostream & out,const Ucesnik ucesnik)
    {
        out<<ucesnik.ime<<endl;
        if(ucesnik.pol==0)
        {
            out<<"zhenski"<<endl;
        }
        else
            out<<"mashki"<<endl;

        out<<ucesnik.vozrast<<endl;
        return out;
    }


    bool operator > (const Ucesnik & ucesnik)
    {
        return (this->vozrast>ucesnik.vozrast);
    }

    friend class Maraton;
};

class Maraton
{
    char lokacija[10];
    Ucesnik *ucesnici;
    int br_ucesnici;
    int capacity;
public:

    /*Maraton()
    {
        strcpy(lokacija,"Skopje");
        br_ucesnici=0;
        capacity=5;
    }
    Maraton(char *lokacija, Ucesnik *ucesnici, int br_ucesnici)
    {
        strcpy(this->lokacija,lokacija);
        this->ucesnici=new Ucesnik[capacity];
        for(int i=0;i<br_ucesnici;i++)
        {
            this->ucesnici[i]=ucesnici[i];
        }
        this->br_ucesnici=br_ucesnici;
    }*/

    Maraton(char *lokacija="Skopje",int capacity=10)
    {
        strcpy(this->lokacija,lokacija);
        br_ucesnici=0;
        this->capacity=capacity;
        this->ucesnici=new Ucesnik[capacity];
        /*for (int i = 0; i < br_ucesnici; i++) { //zaradi ova oti netreba inicjalno na 0 e
            this->ucesnici[i] = ucesnici[i];
        }*/
    }

    Maraton(const Maraton & other)
    {
        strcpy(this->lokacija,other.lokacija);
        this->capacity=other.capacity;
        this->ucesnici=new Ucesnik[other.capacity];
        this->br_ucesnici=other.br_ucesnici; //zaradi ova greshka prvo brojo treba da se klaj
        for(int i=0;i<br_ucesnici;i++)
        {
            this->ucesnici[i]=other.ucesnici[i];
        }

    }

    Maraton & operator =(const Maraton & other)
    {
        if(this!=&other)
        {
            delete [] ucesnici;
            strcpy(this->lokacija,other.lokacija);
            this->ucesnici=new Ucesnik[other.capacity];
            for(int i=0;i<br_ucesnici;i++)
            {
                this->ucesnici[i]=other.ucesnici[i];
            }
            this->br_ucesnici=other.br_ucesnici;
        }
        return *this;
    }

    ~Maraton()
    {
        delete [] ucesnici;
    }

    friend ostream & operator << (ostream & out,const Maraton maraton)
    {
        out<<maraton.lokacija<<" "<<maraton.br_ucesnici<<endl;
        for(int i=0;i<maraton.br_ucesnici;i++)
        {
            out<<maraton.ucesnici[i];
        }
        return out;
    }

    Maraton & operator +=(Ucesnik & ucesnik)
    {
       if(br_ucesnici==capacity)
        {
            Ucesnik *temp=new Ucesnik[2*capacity];
            capacity*=2;
            for(int i=0;i<br_ucesnici;i++)
            {
                temp[i]=ucesnici[i]; //tuka koristime operator =
            }
            delete [] ucesnici;
            ucesnici=temp;
        } //ne e do ova probl
        ucesnici[br_ucesnici]=ucesnik;
        br_ucesnici++;

        return *this;
    }

    double prosecnoVozrast()
    {
        double suma=0,average;
        for(int i=0;i<br_ucesnici;i++)
        {
            suma+=ucesnici[i].vozrast;
        }
        average=suma/br_ucesnici;
        return average;
    }

    void pecatiPomladi(Ucesnik &u)
    {
        for(int i=0;i<br_ucesnici;i++)
        {
            if(ucesnici[i].vozrast<u.vozrast)
                cout<<ucesnici[i];
        }
    }
};

int main()
{
    Ucesnik u1,u2,u;
    cin>>u1>>u2>>u;
    /*cout<<u1<<u2;
    cout<<(u1>u2);
    cout<<endl;*/
    Maraton m;
    cout<<m;

    /*m+=u1;
    m+=u2;
    cout<<m;
    cout<<m.prosecnoVozrast()<<endl;
    m.pecatiPomladi(u);*/
    return 0;
}

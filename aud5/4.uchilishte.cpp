#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Ucenik
{
    char * ime;
    float prosek;
    int shkolska_godina;

public:
    Ucenik(char *ime="Sandra", float prosek=9.0, int shkolskaGodina=2024)
    {

        this->prosek=prosek;
        this->shkolska_godina=shkolskaGodina;
        this->ime=new char[strlen(ime)+1]; //mora prvo ova
        strcpy(this->ime,ime);
    }

    Ucenik(const Ucenik &other)
    {
        this->prosek=other.prosek;
        this->shkolska_godina=other.shkolska_godina;
        this->ime=new char[strlen(other.ime)+1]; //mora prvo ova
        strcpy(this->ime,other.ime);
    }

    Ucenik & operator = (const Ucenik & other)
    {
        if(this!=&other)
        {
            delete [] ime;
            this->prosek=other.prosek;
            this->shkolska_godina=other.shkolska_godina;
            this->ime=new char[strlen(other.ime)+1]; //mora prvo ova
            strcpy(this->ime,other.ime);
        }
        return *this;
    }

    ~Ucenik()
    {
        delete [] ime;
    }

    friend istream & operator >> (istream & in, Ucenik & ucenik){
        in >> ucenik.ime >> ucenik.prosek >> ucenik.shkolska_godina;
        return in;
    }

    friend ostream & operator << (ostream & out,const Ucenik ucenik)
    {
        out<< ucenik.ime<<" "<<ucenik.prosek<<" "<<ucenik.shkolska_godina<<endl;
        return out;
    }

    bool operator > (const Ucenik & other)
    {
        return (this->prosek > other.prosek);
    }
};

class Paralelka
{
    Ucenik *ucenici;
    int br_ucenici;
    int capacity;
public:
    /*Paralelka()
    {
        br_ucenici=0;
        capacity=10;
    }*/

    Paralelka(int capacity=10)
    {
        br_ucenici=0;
        this->capacity=capacity;
        this->ucenici=new Ucenik[capacity];
        /*for (int i = 0; i < br_ucenici; i++) { //zaradi ova oti netreba inicjalno na 0 e
            this->ucenici[i] = ucenici[i];
        }*/
    }

    Paralelka(const Paralelka & other)
    {
        this->br_ucenici=other.br_ucenici;
        this->capacity=other.capacity; //zaradi ova greshka
        this->ucenici=new Ucenik[other.capacity];
        for (int i = 0; i < br_ucenici; ++i) {
            this->ucenici[i] = other.ucenici[i];
        }
    }

    Paralelka & operator = (const Paralelka & other)
    {
        if(this!=&other)
        {
            delete [] ucenici;
            this->br_ucenici=other.br_ucenici;
            this->ucenici=new Ucenik[other.capacity];
            for(int i=0;i<br_ucenici;i++)
                this->ucenici[i]=other.ucenici[i];
        }
        return *this;
    }

    ~Paralelka()
    {
        delete [] ucenici;
    }

    Paralelka & operator +=(const Ucenik &ucenik)
    {
        if(br_ucenici==capacity)
        {
            Ucenik *temp=new Ucenik[2*capacity];
            capacity*=2;
            for(int i=0;i<br_ucenici;i++)
            {
                temp[i]=ucenici[i]; //tuka koristime operator =
            }
            delete [] ucenici;
            ucenici=temp;
        }

        ucenici[br_ucenici]=ucenik;
        br_ucenici++;

        return *this;
    }

    friend ostream  &operator << (ostream & out,const Paralelka paralelka)
    {
        out<<"Br ucenici"<<paralelka.br_ucenici<<" "<<"i kapacitet"<<paralelka.capacity<<endl;
        for(int i=0;i< paralelka.br_ucenici;i++)
        {
            out<<paralelka.ucenici[i];
        }
        return out;
    }
};

int main()
{
    Ucenik s1,s2;
    cin >> s1>>s2;

    /*cout << s1<<s2;
    cout<<(s1>s2);
    cout<<endl;*/

    Paralelka paralelka;
    cout<<paralelka;
    (paralelka+=s1);
    (paralelka+=s2);
    cout<<paralelka;
    return 0;
}

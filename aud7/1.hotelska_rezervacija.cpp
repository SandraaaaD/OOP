#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class HotelReservation
{
protected:
    int br_denovi;
    int br_lica;
    char ime[10];
    char prezime[10];

public:
    HotelReservation(int br_denovi, int br_lica, char *ime, char *prezime)
    {
        this->br_denovi=br_denovi;
        this->br_lica=br_lica;
        strcpy(this->ime,ime);
        strcpy(this->prezime,prezime);
    }

    HotelReservation(const HotelReservation & other)
    {
        this->br_denovi=other.br_denovi;
        this->br_lica=other.br_lica;
        strcpy(this->ime,other.ime);
        strcpy(this->prezime,other.prezime);
    }

    virtual double price()
    {
        return br_lica*br_denovi*25;
    }

    double price(double amount)
    {
        return amount-price();
    }
};


class HalfBoardHotelReservation :public HotelReservation
{

public:
    HalfBoardHotelReservation(int br_denovi, int br_lica, char *ime, char *prezime) : HotelReservation(br_denovi, br_lica, ime, prezime)
    {

    }

    virtual double price()
    {
        //return br_lica*br_denovi*30;
        return HotelReservation::price()*1.2; //25 do 30 = 5 ==20%

    }

    double price(int amount) //nema pottreba od preoptovarvanje nishto ne e razlicno oti ja zema cenata od gore
    {
        return amount-price();
    }

};

class Hotel
{
private:
    char ime[10];
    double saldo;
public:
    Hotel(char *ime="Epinal", double saldo=0)
    {
        strcpy(this->ime,ime);
        this->saldo=saldo;
    }

    Hotel(const Hotel & other)
    {
        strcpy(this->ime,other.ime);
        this->saldo=other.saldo;
    }

    int pay(HotelReservation &hr, double amount) //vidi
    {
        saldo+=hr.price();
        return hr.price(amount);
    }

    double getSaldo() const {
        return saldo;
    }
};

int main()
{
    Hotel h;
    int br_denovi;
    int br_lica;
    char ime[10];
    char prezime[10];

    int n,tip;
    cin>>n;

    HotelReservation **rezervacii=new HotelReservation * [n];


    for(int i=0;i<n;i++)
    {
        cin>>tip;
        cin>>br_denovi>>br_lica>>ime>>prezime;
        if(tip==1)
            rezervacii[i]=new HotelReservation(br_denovi,br_lica,ime,prezime);
        else
            rezervacii[i]=new HalfBoardHotelReservation(br_denovi,br_lica,ime,prezime);

        cout<<rezervacii[i]->price();
    }

    int amount;
    cin>>amount;

    for(int i=0;i<n;i++)
    {
        cout<<h.pay(*rezervacii[i],amount)<<endl; //* pokazuvac kon hotel revervations
    }

    cout<<h.getSaldo();
}

//so ke se sluci ako arg ne e & vo funkc? mozhi da se klaj i *
//se gubi polimorfizmot oti se vika copy konstrktoro sekofasg vidi pak
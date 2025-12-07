#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <string>
using namespace std;

class OutOfBoundException
{
public:
    void message()
    {
        cout<<"Brojot na pin kodovi ne moze da go nadmine dozvolenoto"<<endl;
    }
};


class Karticka{
protected:
    char smetka[16];
    int pin;
    bool povekjePin;
public:
    Karticka(char* smetka=" ",int pin=120456){
        strcpy(this->smetka,smetka);
        this->pin=pin;
        this->povekjePin=false;
    }


    virtual int tezinaProbivanje()  //!!!!!!!!!!!!!! temp (ako imash fja bilo kkakva nekoj da ja menvash goleminata na nekoj od arg, klavaj gi vo temp)
    {
        int brojac=0;
        int temp=pin;
        while (temp>0)
        {
            brojac++;
            temp/=10;
        }
        return brojac;
    }

    bool getDopolnitelenPin() { //mislam vaka treba
        return povekjePin;
    }

    friend ostream & operator << (ostream & out,Karticka &k)
    {
        out<<k.smetka<<": "<<k.tezinaProbivanje()<<endl;
        return out;
    }

    char *getSmetka(){
        return smetka;
    }
};

class SpecijalnaKarticka  :public Karticka
{
    int *dopolnitelni_pinovi;
    int br_dop_pinovi;
    static int p;
public:
    SpecijalnaKarticka(char* smetka=" ",int pin=120456) : Karticka(smetka,pin)
    {
        povekjePin=true;
    }

    int tezinaProbivanje() override
    {
        return Karticka::tezinaProbivanje()+br_dop_pinovi;
    }


    static void smeni_max(int m)
    {
        p=m;
    }


    SpecijalnaKarticka & operator += (int p)
    {
        if(br_dop_pinovi+1>p) //vidi
            throw OutOfBoundException();

        int *temp=new int [br_dop_pinovi+1];         //dali polimorf? ne taka ke beshe ako dodavashe kartichka vbanka
        for(int i=0;i<br_dop_pinovi;i++)
            temp[i]=dopolnitelni_pinovi[i];

        temp[br_dop_pinovi]=p;
        br_dop_pinovi++;

        delete [] dopolnitelni_pinovi;
        dopolnitelni_pinovi=temp;

        return *this;
    }

};

int SpecijalnaKarticka::p=4;

class Banka {
private:
    char naziv[30];
    Karticka *karticki[20];
    int broj;
    static int LIMIT;
public:
    Banka(char *naziv, Karticka** karticki,int broj ){  //ako e daeno,razgledaj
        strcpy(this->naziv,naziv);
        for (int i=0;i<broj;i++){
            //ako kartickata ima dopolnitelni pin kodovi
            if (karticki[i]->getDopolnitelenPin()){
                this->karticki[i]=new SpecijalnaKarticka(*dynamic_cast<SpecijalnaKarticka*>(karticki[i]));
            }
            else this->karticki[i]=new Karticka(*karticki[i]);
        }
        this->broj=broj;
    }


    ~Banka(){
        for (int i=0;i<broj;i++) delete karticki[i];
    }

    //да се дополни класата
    static void setLIMIT(int l)
    {
        LIMIT=l;
    }

    void pecatiKarticki()
    {
        cout<<"Vo bankata "<<naziv<<" moze da se probijat kartickite: "<<endl;
        for(int i=0;i<broj;i++)
        {
            if(karticki[i]->tezinaProbivanje()<=LIMIT)
                cout<<*karticki[i]; //
        }

    }


   /* void dodadiDopolnitelenPin(char * smetka, int novPin)
    {
        for(int i=0;i<broj;i++)
        {
            if(strcmp(karticki[i]->getSmetka(),smetka)==0 && karticki[i]->getDopolnitelenPin()==true)
            {
                karticki[i]+=novPin;
            }
        }
    }*/

    void dodadiDopolnitelenPin(char *smetka, int novPin) { //vidi problemot tuka beshe vo core dumped
        for (int i=0; i<broj; i++)
        {
            if (strcmp(karticki[i]->getSmetka(), smetka) == 0) {
                SpecijalnaKarticka *ptr = dynamic_cast<SpecijalnaKarticka *>(karticki[i]);
                if (ptr) {
                    *ptr += novPin;
                }
            }
        }
    }
};

int Banka::LIMIT=7;


int main(){

    Karticka **niza;
    int n,m,pin;
    char smetka[16];
    bool daliDopolnitelniPin;
    cin>>n;
    niza=new Karticka*[n];
    for (int i=0;i<n;i++){
        cin>>smetka;
        cin>>pin;
        cin>>daliDopolnitelniPin;
        if (!daliDopolnitelniPin)
            niza[i]=new Karticka(smetka,pin);
        else
            niza[i]=new SpecijalnaKarticka(smetka,pin);
    }

    Banka komercijalna("Komercijalna",niza,n);
    for (int i=0;i<n;i++) delete niza[i];
    delete [] niza;
    cin>>m;
    for (int i=0;i<m;i++){
        cin>>smetka>>pin;

        try{
            komercijalna.dodadiDopolnitelenPin(smetka,pin);
        }

        catch (OutOfBoundException & o)
        {
            o.message();
        }



    }

    Banka::setLIMIT(5);

    komercijalna.pecatiKarticki();

}
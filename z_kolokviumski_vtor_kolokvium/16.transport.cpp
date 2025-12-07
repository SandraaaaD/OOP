#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Transport
{
protected:
    char destinaacija[100];
    int cena;
    int km;
public:
    Transport(char *destinaacija="", int cena=0, int km=0)
    {
        strcpy(this->destinaacija,destinaacija);
        this->cena=cena;
        this->km=km;
    }

    Transport(const Transport & other)
    {
        strcpy(this->destinaacija,other.destinaacija);
        this->cena=other.cena;
        this->km=other.km;
    }




    virtual double cenaTransport()=0;

    bool operator < (Transport & t)
    {
        return km<t.km;
    }

    friend ostream & operator << (ostream & out,Transport &t)
    {
        return out<<t.destinaacija<<" "<<t.km<<" "<<t.cenaTransport()<<endl;
    }

    int getCena(){
        return cena;
    }

};

class AvtomobilTransport :public Transport
{
    bool shofer;
public:
    AvtomobilTransport(char *destinaacija=" ", int cena=0, int km=0, bool shofer=0) : Transport(destinaacija, cena, km)
    {
        this->shofer=shofer;
    }

    AvtomobilTransport(Transport &t,bool sofer=0) : Transport(t){
        this->shofer=sofer;
    }

    virtual double cenaTransport()
    {
        if(shofer)
            return this->cena*1.20;
        else
            return this->cena;
    }


};


class KombeTransport :public Transport
{
    int br_patnici;
public:
    KombeTransport(char *destinaacija=" ", int cena=0, int km=0, int br_patnici=0) : Transport(destinaacija, cena, km)
    {
        this->br_patnici=br_patnici;
    }

    KombeTransport(Transport &t,int patnici=0) : Transport(t){

        this->br_patnici=patnici;

    }

    virtual double cenaTransport()
    {
        return this->cena-(br_patnici*200);
    }

};

/*void pecatiPoloshiPonudi(Transport **transporti, int n,Transport &t)
{
    Transport **poskapi=new Transport * [n];
    int k=0;
    for(int i=0;i<n;i++)
    {
        if(transporti[i]->cenaTransport()>t.cenaTransport())
        {
            poskapi[k]=transporti[i];
            k++;
        }
    }

    for(int i=0;i<k;i++)
    {
        cout<<*poskapi[i];
    }



    for(int i=0;i<k;i++)
    {
        for(int j=0;j<k-1-i;j++)
        {
            if(*poskapi[j+1]<*poskapi[j])
                swap(poskapi[j],poskapi[j+1]);
        }
    }

    for(int i=0;i<k;i++)
    {
        cout<<*poskapi[i];
    }
}*/

void pecatiPoloshiPonudi1(Transport **transporti, int n,Transport &t)
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n-1-i;j++)
        {
            if(*transporti[j+1]<*transporti[j])
            {
                swap(transporti[j],transporti[j+1]);
            }

        }
    }

    for(int i=0;i<n;i++)
    {
        if(transporti[i]->cenaTransport()>t.cenaTransport())
            cout<<*transporti[i];
    }
}


void pecatiPoloshiPonudi(Transport **transporti, int n,Transport &t)
{
    int brojac=0;
    for(int i=0;i<n;i++)
    {
        if(transporti[i]->cenaTransport()>t.cenaTransport())
            brojac++;
    }

    Transport ** nova=new Transport * [brojac];
    int k=0;
    for(int i=0;i<n;i++)
    {
        if(transporti[i]->cenaTransport()>t.cenaTransport())
        {
            nova[k]=transporti[i];
            k++;
        }
    }

    for(int i=0;i<brojac;i++)
    {
        for(int j=0;j<brojac-1-i;j++)
        {
            if(*nova[j+1]<*nova[j])
            {
                swap(nova[j],nova[j+1]);
            }
        }
    }

    for(int i=0;i<brojac;i++)
    {
        cout<<*nova[i];
    }
}



int main(){

    char destinacija[20];
    int tip,cena,rastojanie,lugje;
    bool shofer;
    int n;
    cin>>n;
    Transport  **ponudi;
    ponudi=new Transport *[n];

    for (int i=0;i<n;i++){

        cin>>tip>>destinacija>>cena>>rastojanie;
        if (tip==1) {
            cin>>shofer;
            ponudi[i]=new AvtomobilTransport(destinacija,cena,rastojanie,shofer);

        }
        else {
            cin>>lugje;
            ponudi[i]=new KombeTransport(destinacija,cena,rastojanie,lugje);
        }
    }

    /*for(int i=0;i<n;i++)
    {
        cout<<*ponudi[i];
    }*/

    AvtomobilTransport nov("Ohrid",2000,600,false);
    pecatiPoloshiPonudi(ponudi,n,nov);



    for (int i=0;i<n;i++) delete ponudi[i];
    delete [] ponudi;
    return 0;
}
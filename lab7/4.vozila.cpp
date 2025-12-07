#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Vozilo
{
protected:
    float masa;
    int shirina;
    int visina;
public:
    Vozilo(float masa=5.0, int shirina=3, int visina=1)
    {
        this->masa=masa;
        this->shirina=shirina;
        this->visina=visina;
    }

    Vozilo(const Vozilo & other)
    {
        this->masa=other.masa;
        this->shirina=other.shirina;
        this->visina=other.visina;
    }

    virtual int vratiDnevnaCena()
    {

    }

    float getMasa() const {
        return masa;
    }

    int getShirina() const {
        return shirina;
    }
};

class Avtomobil :public Vozilo
{
    int br_vrati;
public:
    Avtomobil(float masa=5.0, int shirina=3, int visina=1,int br_vrati=4) : Vozilo(masa,shirina,visina)
    {
        this->br_vrati=br_vrati;
    }

    Avtomobil(const Avtomobil & other) : Vozilo(other)
    {
        this->br_vrati=other.br_vrati;
    }

    virtual int vratiDnevnaCena()
    {
        if(br_vrati<5)
            return 100;
        else
            return 130;

    }


};

class Avtobus :public Vozilo
{
    int br_patnici;
public:
    Avtobus(float masa=5.0, int shirina=3, int visina=1,int br_patnici=40) : Vozilo(masa,shirina,visina)
    {
        this->br_patnici=br_patnici;
    }

    Avtobus(const Avtobus & other) : Vozilo(other)
    {
        this->br_patnici=other.br_patnici;
    }

    virtual int vratiDnevnaCena()
    {
        return 5*br_patnici;
    }

};

class Kamion :public Vozilo
{
    float masa_tovar;
public:
    Kamion(float masa=5.0, int shirina=3, int visina=1,float masa_tovar=2.2) : Vozilo(masa,shirina,visina)
    {
        this->masa_tovar=masa_tovar;
    }

    Kamion(const Kamion & other) : Vozilo(other)
    {
        this->masa_tovar=other.masa_tovar;
    }

    virtual int vratiDnevnaCena()
    {
        return (masa+masa_tovar)*0.02;
    }


    float getMasaTovar() const {
        return masa_tovar;
    }

};




class ParkingPlac
{
    Vozilo **vozila;
    int br_vozila;

    void copy(const ParkingPlac & other)
    {
        this->br_vozila=other.br_vozila;
        this->vozila=new Vozilo * [other.br_vozila];
        for(int i=0;i<other.br_vozila;i++)
            this->vozila[i]=other.vozila[i];
    }

public:
    ParkingPlac()
    {
        br_vozila=0;
        vozila=new Vozilo * [br_vozila]; //nemora tie napred gi ima gore
    }

    ParkingPlac(Vozilo **vozila, int br_vozila)
    {
        this->br_vozila=br_vozila;
        this->vozila=new Vozilo * [br_vozila];
        for(int i=0;i<br_vozila;i++)
            this->vozila[i]=vozila[i];
    }

    ParkingPlac(const ParkingPlac & other)
    {
        copy(other);
    }

    ParkingPlac & operator = (const ParkingPlac & other)
    {
        if(this!=&other)
        {
            delete [] vozila;
            copy(other);
        }
        return *this;
    }

    ~ParkingPlac()
    {
        delete [] vozila;
    }

    ParkingPlac & operator +=(Vozilo *v) //vidi zoshto
    {
        Vozilo **temp=new Vozilo * [br_vozila+1];
        for(int i=0;i<br_vozila;i++)
        {
            temp[i]=vozila[i];
        }

        temp[br_vozila]=v; //vidi zoshto
        br_vozila++;

        delete [] vozila;
        vozila=temp;

        return *this;
    }








    float presmetajVkupnaMasa()
    {
        float vkm=0;
        for(int i=0;i<br_vozila;i++)
        {
            vkm+=vozila[i]->getMasa();
        }
        return vkm;
    }

    int brojVozilaPoshirokiOd(int l)
    {
        int br=0;
        for(int i=0;i<br_vozila;i++)
        {
            if(vozila[i]->getShirina()>l)
                br++;
        }
        return br;
    }

    void pecati()
    {
        int x=0,y=0,z=0;
        for(int i=0;i<br_vozila;i++)
        {
            Kamion * castedK = dynamic_cast<Kamion *>(vozila[i]);
            if(castedK!=0)
                z++;
            else
            {
                Avtomobil * castedA = dynamic_cast<Avtomobil *>(vozila[i]);
                if(castedA!=0)
                    x++;
                else
                    y++;
            }
        }
        cout<<"Avtomobili: "<<x<<endl;
        cout<<"Avtobusi: "<<y<<endl;
        cout<<"Kamioni: "<<z<<endl;

    }


    int pogolemaNosivostOd(Vozilo& v)
    {
        int brojac=0;
        for(int i=0;i<br_vozila;i++)
        {
            Kamion * castedK = dynamic_cast<Kamion *>(vozila[i]);
            if(castedK!=0)
            {
                if(castedK->getMasaTovar()>v.getMasa())
                    brojac++;
            }
        }
        return brojac;
    }



    int vratiDnevnaZarabotka() //vidi dali treba so tipot
    {
        int zar=0;
        for(int i=0;i<br_vozila;i++)
        {
            zar+=vozila[i]->vratiDnevnaCena();
        }
        return zar;
    }


};

int main ()
{
    ParkingPlac p;

    int n;
    cin>>n;
    int shirina,visina, broj;
    float masa,nosivost;
    for (int i=0;i<n;i++){
        int type;
        cin>>type;
        if(type==1){
            cin>>masa>>shirina>>visina>>broj;
            Avtomobil *a=new Avtomobil(masa,shirina,visina,broj);
            p+=a;
        }
        if(type==2){
            cin>>masa>>shirina>>visina>>broj;
            p+=new Avtobus(masa,shirina,visina,broj);
        }
        if(type==3){
            cin>>masa>>shirina>>visina>>nosivost;
            p+=new Kamion(masa,shirina,visina,nosivost);
        }
    }

    p.pecati();

    cout<<"\nZarabotkata e "<<p.vratiDnevnaZarabotka()<<endl;
    cout<<"Vkupnata masa e "<<p.presmetajVkupnaMasa()<<endl;
    cout<<"Brojot poshiroki od 5 e "<<p.brojVozilaPoshirokiOd(5)<<endl;
    Avtomobil a(1200,4,3,5);
    cout<<"Brojot na kamioni so nosivost pogolema od avtomobilot e "<<p.pogolemaNosivostOd(a)<<endl;
}
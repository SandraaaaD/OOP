#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <string>
using namespace std;

enum Tip{smartfon,kompjuter};
const char *tips[]={"Mobilen","Laptop"};


class InvalidProductionDate
{
public:
    void message()
    {
        cout<<"Невалидна година на производство"<<endl;
    }
};
class Device
{
protected:
    char model[100];
    Tip tip;
    static float h_proverka;
    int godina_proizvodstvo;
public:
    Device(char *model="", Tip tip=kompjuter, int godina_proizvodstvo=2020)
    {
        strcpy(this->model,model);
        this->tip=tip;
        this->godina_proizvodstvo=godina_proizvodstvo;
    }

    static void setPocetniCasovi(float h)
    {
        h_proverka=h;
    }

    float vk_casovi()
    {
        float c=h_proverka;
        if(godina_proizvodstvo>2015)
            c+=2;
        if(tip==1)
            c+=2;
        return c;
    }

    friend ostream & operator << (ostream & out,Device d)
    {
        out<<d.model<<endl;
        out<<tips[d.tip]<<" "<<d.vk_casovi()<<endl;
        return out;
    }

    int getGodinaProizvodstvo()
    {
        return godina_proizvodstvo;
    }

};

float Device::h_proverka=1;


class MobileServis
{
    char adresa[100];
    Device * uredi;
    int br_uredi;
public:
    MobileServis(char *adresa)
    {
        strcpy(this->adresa,adresa);
        br_uredi=0;
        this->uredi=new Device [br_uredi];
    }

    MobileServis & operator += (Device & d)
    {
        if(d.getGodinaProizvodstvo()>2019 || d.getGodinaProizvodstvo()<2000)
        {
            throw InvalidProductionDate();
        }

        Device * temp=new Device [br_uredi+1];
        for(int i=0;i<br_uredi;i++)
        {
            temp[i]=uredi[i];
        }

        temp[br_uredi]=d;
        br_uredi++;

        delete[] uredi;
        uredi=temp;

        return *this;
    }

    void pecatiCasovi()
    {
        cout<<"Ime: "<<adresa<<endl;
        for(int i=0;i<br_uredi;i++)
        {
            cout<<uredi[i];
        }
    }

    /*void pecatiCasovi()
    {
        float suma=0;
        for(int i=0;i<br_uredi;i++)
        {
           suma+=uredi[i].vk_casovi();
        }
        cout<<"Pecati casovi: "<<suma<<endl;
    }*/
};

int main()
{
    int testCase;
    cin >> testCase;
    char ime[100];
    int tipDevice;
    int godina;
    int n;
    Device devices[50];
    if (testCase == 1){
        cout << "===== Testiranje na klasite ======" << endl;
        cin >> ime;
        cin >> tipDevice;
        cin >> godina;
        Device ig(ime,(Tip)tipDevice,godina);
        cin>>ime;
        MobileServis t(ime);
        cout<<ig;
    }
    if (testCase == 2){
        cout << "===== Testiranje na operatorot += ======" << endl;
        cin>>ime;
        cin >> n;
        MobileServis t(ime);
        for(int i=0;i<n;i++)
        {
            cin >> ime;
            cin >> tipDevice;
            cin >> godina;
            Device tmp(ime,(Tip)tipDevice,godina);
            t+=tmp;
        }
        t.pecatiCasovi();
    }
    if (testCase == 3){
        cout << "===== Testiranje na isklucoci ======" << endl;
        cin>>ime;
        cin >> n;
        MobileServis t(ime);
        for(int i=0;i<n;i++)
        {
            cin >> ime;
            cin >> tipDevice;
            cin >> godina;
            Device tmp(ime,(Tip)tipDevice,godina);
            try{
                t+=tmp;
            }
            catch (InvalidProductionDate & i)
            {
                i.message();
            }
        }
        t.pecatiCasovi();
    }
    if (testCase == 4){
        cout <<"===== Testiranje na konstruktori ======"<<endl;
        cin>>ime;
        cin >> n;
        MobileServis t(ime);
        for(int i=0;i<n;i++)
        {
            cin >> ime;
            cin >> tipDevice;
            cin >> godina;
            Device tmp(ime,(Tip)tipDevice,godina);
            try{
                t+=tmp;
            }
            catch (InvalidProductionDate & i)
            {
                i.message();
            }
        }
        MobileServis t2 = t;
        t2.pecatiCasovi();
    }
    if (testCase == 5){
        cout << "===== Testiranje na static clenovi ======" << endl;
        cin>>ime;
        cin >> n;
        MobileServis t(ime);
        for(int i=0;i<n;i++)
        {
            cin >> ime;
            cin >> tipDevice;
            cin >> godina;
            Device tmp(ime,(Tip)tipDevice,godina);

            t+=tmp;
        }
        t.pecatiCasovi();
        cout << "===== Promena na static clenovi ======" << endl;
        Device::setPocetniCasovi(2);
        t.pecatiCasovi();
    }

    if (testCase == 6){
        cout << "===== Testiranje na kompletna funkcionalnost ======" << endl;
        cin>>ime;
        cin >> n;
        MobileServis t(ime);
        for(int i=0;i<n;i++)
        {
            cin >> ime;
            cin >> tipDevice;
            cin >> godina;
            Device tmp(ime,(Tip)tipDevice,godina);
            try{
                t+=tmp;
            }
            catch (InvalidProductionDate & i)
            {
                i.message();
            }
        }
        Device::setPocetniCasovi(3);
        MobileServis t2 = t;
        t2.pecatiCasovi();
    }

    return 0;

}


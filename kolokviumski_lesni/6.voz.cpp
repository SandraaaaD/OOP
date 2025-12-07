#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Voz
{
    char realcija[50];
    float br_km;
    int br_patnici;

public:
    Voz(char realcija[]="Bitola-Skopje",float br_km=50,int br_patnici=100)
    {
        strcpy(this->realcija,realcija);
        this->br_km=br_km;
        this->br_patnici=br_patnici;
    }

    Voz(const Voz & other)
    {
        strcpy(this->realcija,other.realcija);
        this->br_km=other.br_km;
        this->br_patnici=other.br_patnici;
    }

    void print_voz()
    {
        cout<<"Najkratka relacija: "<<realcija<<" ("<<br_km<<"km)";
    }

    int get_km()
    {
        return br_km;
    }
};

class ZeleznickaStanica
{
    char grad[50];
    Voz voz[100];
    int br_vozovi;
public:
    ZeleznickaStanica()
    {
        strcpy(grad,"Skopje");
        br_vozovi=0;
    }

    ZeleznickaStanica(char grad[],Voz voz[],int br_vozovi)
    {
        strcpy(this->grad,grad);
        for(int i=0;i<br_vozovi;i++)
        {
            this->voz[i]=voz[i];
        }
        this->br_vozovi=br_vozovi;
    }

    char * get_grad()
    {
        return grad;
    }

    int get_br_vozovi()
    {
        return br_vozovi;
    }

    friend void najkratkaRelacija(ZeleznickaStanica *zs, int n, char *grad);
};

void najkratkaRelacija(ZeleznickaStanica *zs, int n, char *grad)
{
    Voz tochen;
    int najmalku_km=10000;
    for(int i=0;i<n;i++)
    {
        if(strcmp(zs->get_grad(),grad)==0)
        {
            for(int j=0;j<zs->get_br_vozovi();j++)
            {
                if(zs[i].voz[j].get_km()<najmalku_km)
                {
                    tochen=zs[i].voz[j];
                    najmalku_km=zs[i].voz[j].get_km();
                }
            }
        }
    }
    tochen.print_voz();
}

/////////

int main(){

    int n;
    cin>>n; //se cita brojot na zelezlnichki stanici
    char grad_[50];
    Voz voz[100];
    int br_vozovi;
    char realcija[50];
    float br_km;
    int br_patnici;

    ZeleznickaStanica zStanica[100];
    for (int i=0;i<n;i++)
    {
        cin>>grad_>>br_vozovi;
        for(int j=0;j<br_vozovi;j++)
        {
            cin>>realcija>>br_km>>br_patnici;
            voz[j]=Voz(realcija,br_km,br_patnici);
        }
        zStanica[i]=ZeleznickaStanica(grad_,voz,brz)
    }

    char grad[25];
    cin>>grad;

    najkratkaRelacija(zStanica,n,grad);
    return 0;
}

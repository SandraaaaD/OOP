#include <iostream>
#include <cmath>
using namespace std;

struct Engine
{
    int konjska_sila;
    int vrtezhen_moment;
};

struct Car
{
    char ime_na_proizvoditel[10];
    int godina_na_proizvodnstvo;
    Engine motor;
};

void read_engine(Engine * motor)
{
    cin>>motor->konjska_sila>>motor->vrtezhen_moment;
}

void read_car(Car * kola)
{
    cin>>kola->ime_na_proizvoditel>>kola->godina_na_proizvodnstvo;
    read_engine(&kola->motor);
}

void print_engine(Engine motor)
{
    cout<<"Horsepower: "<<motor.konjska_sila<<endl;
    cout<<"Torque: "<<motor.vrtezhen_moment<<endl;
}

void print_car(Car kola)
{
    cout<<"Manufacturer: "<<kola.ime_na_proizvoditel<<endl;
    //cout<<"Year: "<<kola.godina_na_proizvodnstvo<<endl;
    print_engine(kola.motor);
}

void dve_najmali(Car kola[],int n,int kolku_najmali)
{
    Car najmala[100];
    int indeks_najmala;
    for(int i=0;i<kolku_najmali;i++)
    {
        najmala[i]=kola[0];
        indeks_najmala=0;
        for(int j=1;j<n;j++)
        {
            if(kola[j].motor.konjska_sila<najmala[i].motor.konjska_sila)
            {
                najmala[i]=kola[j];
                indeks_najmala=j;
            }
        }
        for(int k=indeks_najmala;k<n;k++)
        {
            kola[k]=kola[k+1];
        }
        n--;
    }

    Car kraj=najmala[0];

    for(int i=1;i<kolku_najmali;i++)
    {
        if(najmala[i].motor.vrtezhen_moment>kraj.motor.vrtezhen_moment)
            kraj=najmala[i];
    }
    print_car(kraj);
}

int main()
{
    int n;
    cin>>n;
    Car kola[100];
    for(int i=0;i<n;i++)
    {
        read_car(&kola[i]);
    }

    dve_najmali(kola,n,2);
    return 0;
}
#include <iostream>
#include <cstring>
using namespace std;
struct Grad
{
    char ime[100];
    int br_zhiteli;

};

struct Pretsedatel
{
    char ime[100];
    char prezime[100];
    char partija[100];

};

typedef struct Drzhava
{
    char ime[100];
    Pretsedatel pretsedatel;
    Grad glaven_grad;
    int br_zhiteli;

}Drzhava;

void read_grad(Grad * g)
{
    cin>>g->ime>>g->br_zhiteli;
}

void read_pretsedatel(Pretsedatel * p)
{
    cin>>p->ime>>p->prezime>>p->partija;
}

void read_drzhava(Drzhava * d)
{
    cin>>d->ime;
    read_pretsedatel(&d->pretsedatel);
    read_grad(&d->glaven_grad);
    cin>>d->br_zhiteli;
}

void compare(Drzhava d[],int n)
{
    char ime_kraj[100];
    char prezime_kraj[100];
    int max=0;
    for(int i=0;i<n;i++)
    {
        if(d[i].glaven_grad.br_zhiteli>max)
        {
            max=d[i].glaven_grad.br_zhiteli;
            strcpy(ime_kraj,d[i].pretsedatel.ime);
            strcpy(prezime_kraj,d[i].pretsedatel.prezime);
        }
    }

    cout<<ime_kraj<<" "<<prezime_kraj;
}






void print_grad(Grad g)
{
    cout<<g.ime<<" "<<g.br_zhiteli<<endl;
}

void print_pretsedatel(Pretsedatel p)
{
    cout<<p.ime<<" "<<p.prezime<<" "<<p.partija<<endl;
}

void print_drzhava(Drzhava d)
{
    cout<<d.ime<<endl;
    print_pretsedatel(d.pretsedatel);
    print_grad(d.glaven_grad);
    cout<<d.br_zhiteli<<endl;
}


void compare2(Drzhava d[],int n)
{
    Drzhava kraj;
    int max=0;
    for(int i=0;i<n;i++)
    {
        if(d[i].glaven_grad.br_zhiteli>max)
        {
            max=d[i].glaven_grad.br_zhiteli;
            kraj=d[i];
        }
    }
    print_drzhava(kraj);
}

void compare3(Drzhava d[],int n)
{
    Drzhava max=d[0];
    for(int i=1;i<n;i++)
    {
        if(d[i].glaven_grad.br_zhiteli>max.glaven_grad.br_zhiteli)
        {
            max=d[i];
        }
    }
    print_drzhava(max);
}

int main()
{
    Drzhava d[100];
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        read_drzhava(&d[i]);
        //print_drzhava(d);
    }
    compare3(d,n);
    return 0;
}


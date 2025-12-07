#include <iostream>
#include <cstring>
using namespace std;

class BasketballPLayer
{
private:
    char ime[50];
    char prezime[50];
    int broj_na_dres;
    int poeni[5];
    float average;
public:
    BasketballPLayer() //defaulten
    {
        strcpy(ime,"Nikola");
        strcpy(prezime,"Nikolovski");
        broj_na_dres=7;
        for(int i=0;i<3;i++)
        {
            poeni[i]=0;
        }
    }

    BasketballPLayer(char _ime[],char _prezime[],int _broj_na_dres,int _poeni[]) //so argumenti
    {
        strcpy(ime,_ime);
        strcpy(prezime,_prezime);
        broj_na_dres=_broj_na_dres;
        for(int i=0;i<3;i++)
        {
            poeni[i]=_poeni[i];
        }
    }

    void postavuvanje_na_average()
    {
        float zbir=0;
        for(int i=0;i<3;i++)
        {
            zbir+=poeni[i];
        }
        average=zbir/3;
    }

    float get_average()
    {
        return average;
    }

    void get_name(char dobieno_ime[])
    {
        strcpy(dobieno_ime,ime);
    }

    void print_player()
    {
        cout<<ime<<" "<<prezime<<" "<<broj_na_dres<<" ";
        for(int i=0;i<3;i++)
        {
            cout<<poeni[i]<<" ";
        }
        cout<<average<<endl;
    }
};

void pechatenje_igrach_so_najvisoko_average(BasketballPLayer b[],int n)
{
    int max_average=b[0].get_average();
    BasketballPLayer max=b[0];
    for(int i=1;i<n;i++)
    {
        if(b[i].get_average()>max_average)
        {
            max_average=b[i].get_average();
            max=b[i];
        }
    }

    max.print_player();
}

void sortiranje_spored_averages(BasketballPLayer b[],int n)
{
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-1-i;j++)
        {
            if(b[j].get_average()>b[j+1].get_average())
                swap(b[j],b[j+1]);
        }
    }
}

int main()
{
    BasketballPLayer b[100];
    char ime[50];
    char prezime[50];
    int broj_na_dres;
    int poeni[5];
    int n;
    cin>>n;
    float average;
    cin>>average;
    char ime_za_proverka[10];
    cin>>ime_za_proverka;
    char dobieno_ime[10];

    for(int i=0;i<n;i++)
    {
        cin>>ime>>prezime>>broj_na_dres;
        for(int j=0;j<3;j++)
        {
            cin>>poeni[j];
        }
        b[i]=BasketballPLayer(ime,prezime,broj_na_dres,poeni);
        b[i].postavuvanje_na_average();
    }

    for(int i=0;i<n;i++)
    {
        b[i].get_name(dobieno_ime);
        if(strcmp(dobieno_ime,ime_za_proverka)==0)
        {
            cout<<"Igrach so tochno ime e: "<<b[i].get_average()<<endl; //proba samo edno
            b[i].print_player();
        }
    }
    cout<<endl;


    for(int i=0;i<n;i++)
    {
        if(b[i].get_average()==average)
        {
            cout<<"Igrach so najvisok prosekn e: ";
            b[i].print_player();
        }
    }
    cout<<endl;



    sortiranje_spored_averages(b,n);
    cout<<"Sortirani: "<<endl;
    for(int i=0;i<n;i++)
    {
        b[i].print_player();
    }
    cout<<endl;

    cout<<"igrach so najvisoko average e: ";
    pechatenje_igrach_so_najvisoko_average(b,n);
    cout<<endl;
    return 0;
}


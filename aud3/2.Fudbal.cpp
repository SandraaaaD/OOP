#include<iostream>
#include <cstring>
#include <cmath>
using namespace std;

class Ekipa
{
private:
    char ime[50];
    int godina;
    char grad[50];
public:
    Ekipa()
    {
        strcpy(ime,"Barsa");
        godina=1970;
        strcpy(grad,"Barcelona");
    }

    Ekipa(char _ime[],int _godina,char _grad[])
    {
        strcpy(ime,_ime);
        godina=_godina;
        strcpy(grad,_grad);
    }

    Ekipa(const Ekipa &other)
    {
        strcpy(ime,other.ime);
        godina=other.godina;
        strcpy(grad,other.grad);
    }

    void print_ekipa()
    {
        cout<<ime<<" "<<godina<<" "<<grad<<endl;
    }

    bool isti(Ekipa other)
    {
        if(strcmp(ime,other.ime)==0)
            return true;
        else
            return false;
    }

    friend bool isti_nadvoreshna(Ekipa ekipa1,Ekipa ekipa2);

};

bool isti_nadvoreshna(Ekipa ekipa1,Ekipa ekipa2)
{
    if(strcmp(ekipa1.ime,ekipa2.ime)==0)
        return true;
    else
        return false;
}

class Natprevar
{
    Ekipa domakin;
    Ekipa gostin;
    int golovi_domakin;
    int golovi_gostin;
public:
    Natprevar() //defaulten
    {
        golovi_domakin=0;
        golovi_gostin=0;

    }

    Natprevar(Ekipa _domakin, Ekipa _gostin, int _golovi_domakin,int _golovi_gostin) //so argumenti
    {
        domakin=_domakin;
        gostin=_gostin;
        golovi_domakin=_golovi_domakin;
        golovi_gostin=_golovi_gostin;
    }

    Natprevar(const Natprevar &other)
    {
        domakin=other.domakin;
        gostin=other.gostin;
        golovi_domakin=other.golovi_domakin;
        golovi_gostin=other.golovi_gostin;
    }

    bool revans_vnatreshen(Natprevar natprevar2)
    {
        if(domakin.isti(natprevar2.gostin) && gostin.isti(natprevar2.domakin))
            return true;
        else
            return false;
    }

    friend bool revans_nadvoreshen(const Natprevar natprevar1, const Natprevar natprevar2);
    friend Ekipa duel(Natprevar natprevar1,Natprevar natprevar2);
};

bool revans_nadvoreshen(Natprevar natprevar1,Natprevar natprevar2)
{
    /*if(natprevar1.domakin.isti(natprevar2.gostin) && natprevar1.gostin.isti(natprevar2.domakin))
        return true;
    else
        return false;*/
    return isti_nadvoreshna(natprevar1.domakin,natprevar2.gostin) && isti_nadvoreshna(natprevar1.gostin,natprevar2.domakin);
}

Ekipa duel(Natprevar natprevar1,Natprevar natprevar2) //mozhi i so void
{
    if(revans_nadvoreshen(natprevar1,natprevar2))
    {
        int golovi1=natprevar1.golovi_domakin+natprevar2.golovi_gostin; //kako da napram da ne raboti vaka
        int golovi2=natprevar1.golovi_gostin+natprevar2.golovi_domakin;
        if(golovi1==0 && golovi2==0)
            cout<<"0";
        else if(golovi1>golovi2)
            return natprevar1.domakin;
        else
            return natprevar1.gostin;
    }
    else
        cout<<"Natprevarite ne se sovpagjaat";
}


int main()
{
    Ekipa ekipa1;
    Ekipa ekipa2("Real",1987,"Madrid");
    int golovi_domakin;
    int golovi_gostin;

    Natprevar natprevar1(ekipa1,ekipa2,10,5);
    Natprevar natprevar2(ekipa2,ekipa1,7,8);

    cout<<natprevar1.revans_vnatreshen(natprevar2)<<endl;
    cout<<revans_nadvoreshen(natprevar1,natprevar2)<<endl;

    duel(natprevar1,natprevar2).print_ekipa(); //mozhi i poinaku
    return 0;
}
#include<iostream>
#include <cstring>
#include <cmath>
using namespace std;

class SpaceObejct
{
private:
    char ime[50];
    char tip[50];
    int oddalechenost;
public:
    SpaceObejct()
    {
        strcpy(ime,"Alko");
        strcpy(tip,"golem");
        oddalechenost=20;
    }

    SpaceObejct(char _ime[], char _tip[],int _oddalechenost)
    {
        strcpy(ime,_ime);
        strcpy(tip,_tip);
        oddalechenost=_oddalechenost;
    }

    SpaceObejct(SpaceObejct &other)
    {
        strcpy(ime,other.ime);
        strcpy(tip,other.tip);
        oddalechenost=other.oddalechenost;
    }

    int get_oddalechenost()
    {
        return oddalechenost;
    }


    void print_spaceobj()
    {
        cout<<ime<<" "<<tip<<" - distance: "<<oddalechenost<<" light years away from earth"<<endl;
    }

    /*void swap1(SpaceObejct &other)
    {
        swap(ime,other.ime);
    }*/


    void swap(SpaceObejct& other)
        {
        // Swap ime
        std::swap(ime, other.ime);
        // Swap tip
        std::swap(tip, other.tip);
        // Swap oddalechenost
        std::swap(oddalechenost, other.oddalechenost);
    }
};



void sort_spaceobjects(SpaceObejct objekt[],int br_na_objekti)
{
    for(int i=0;i<br_na_objekti;i++)
    {
        for(int j=0;j<br_na_objekti-1-i;j++)
        {
            if(objekt[j].get_oddalechenost()>objekt[j+1].get_oddalechenost())
                objekt[j].swap(objekt[j+1]);
        }
    }
}

class Alien
{
    char ime_alien[50];
    int godini;
    char zemja_dom[50];
    int br_na_objekti;
    SpaceObejct objekt[100];
public:
    Alien()
    {
        strcpy(ime_alien,"Sara");
        godini=15;
        strcpy(zemja_dom,"Makedonija");
        br_na_objekti=2;
    }

    Alien(char _ime[],int _godini,char _zemja_dom[],int _br_na_objekti,SpaceObejct _objekt[])
    {
        strcpy(ime_alien,_ime);
        godini=_godini;
        strcpy(zemja_dom,_zemja_dom);
        br_na_objekti=_br_na_objekti;
        for(int i=0;i<br_na_objekti;i++)
        {
            objekt[i]=_objekt[i];
        }
    }


    SpaceObejct get_object_closest_to_earth()
    {
        int min=objekt[0].get_oddalechenost();
        SpaceObejct najblizok=objekt[0];
        for(int i=1;i<br_na_objekti;i++)
        {
            if(objekt[i].get_oddalechenost()<min)
            {
                min=objekt[i].get_oddalechenost();
                najblizok=objekt[i];
            }
        }
        return najblizok;
    }




    void print_alien()
    {
        cout<<ime_alien<<" "<<godini<<" "<<zemja_dom<<" "<<br_na_objekti<<endl;
        sort_spaceobjects(objekt,br_na_objekti);
        for(int i=0;i<br_na_objekti;i++)
            objekt[i].print_spaceobj();
        //get_object_closest_to_earth().print_spaceobj();
    }
};

int main()
{
    Alien alien[100];
    char ime[50];
    char tip[50];
    int oddalechenost;
    char ime_alien[50];
    int godini;
    char zemja_dom[50];
    int br_na_objekti;
    SpaceObejct objekt[100];
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        cin>>ime_alien>>godini>>zemja_dom>>br_na_objekti;
        for(int j=0;j<br_na_objekti;j++)
        {
            cin>>ime>>tip>>oddalechenost;
            objekt[j]=SpaceObejct(ime,tip,oddalechenost);
        }
        alien[i]=Alien(ime_alien,godini,zemja_dom,br_na_objekti,objekt);
    }

    for(int i=0;i<n;i++)
    {
        alien[i].print_alien();
    }

    return 0;
}




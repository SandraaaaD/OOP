#include<iostream>
#include <cstring>
#include <cmath>
using namespace std;

class Boy {
private:
    char ime[50];
    char preizme[50];
    int godini;
public:
    Boy()
    {
        strcpy(ime,"Trajan");
        strcpy(preizme,"Trajanovski");
        godini=20;
    }

    Boy(char _ime[],char _prezime[],int _godini)
    {
        strcpy(ime,_ime);
        strcpy(preizme,_prezime);
        godini=_godini;
    }

    Boy(const Boy &other)
    {
        strcpy(ime,other.ime);
        strcpy(preizme,other.preizme);
        godini=other.godini;
    }

    void print_boy()
    {
        cout<<"Ime: "<<ime<<" Prezime: "<<preizme<<" Godini: "<<godini<<endl;
    }

    int getAge()
    {
        return godini;
    }
};

class Girl {
private:
    char ime[50];
    char preizme[50];
    int godini;
public:
    Girl()
    {
        strcpy(ime,"Trajanka");
        strcpy(preizme,"Trajanovska");
        godini=18;
    }

    Girl(char _ime[],char _prezime[],int _godini)
    {
        strcpy(ime,_ime);
        strcpy(preizme,_prezime);
        godini=_godini;
    }

    Girl(const Girl &other)
    {
        strcpy(ime,other.ime);
        strcpy(preizme,other.preizme);
        godini=other.godini;
    }

    void print_girl()
    {
        cout<<"Ime: "<<ime<<" Prezime: "<<preizme<<" Godini: "<<godini<<endl;
    }

    int getAge()
    {
        return godini;
    }
};

class Date
{
private:
    Boy momche;
    Girl devojche;
public:
    Date()
    {
        //nema potreba da ima argument oti ke gi zemi efaultinite na Boy i Girl
    }

    Date(Boy _momche, Girl _devojche)
    {
        momche=_momche;
        devojche=_devojche;
    }

    void print() {
        cout<<"Date participants:"<<endl;
        momche.print_boy();
        devojche.print_girl();

    }

    bool is_match()
    {
        if(abs(momche.getAge()-devojche.getAge())<5)
            return true;
        else
            return false;
    }
};

int main()
{
    Boy m("Jovan","Jovanovski",30);
    Girl d("Jovana","Jovanovska",19);
    Date date(m,d);
    date.print();
    if(date.is_match())
        cout<<"da";
    else
        cout<<"ne";
    return 0;
}




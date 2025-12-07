#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Gitara
{
    char seriski[25];
    double nabavna;
    int godinaProizvodstvo;
    char tip[40];
public:
    Gitara(char *tip=" ",char * seriski =" ",int godinaProizvodstvo=0,double nabavna =0)
    {
        strcpy(this->tip,tip);
        strcpy(this->seriski,seriski);
        this->godinaProizvodstvo = godinaProizvodstvo;
        this->nabavna = nabavna;
    }
    Gitara(const Gitara &other)
    {
        strcpy(tip,other.tip);
        strcpy(seriski,other.seriski);
        godinaProizvodstvo = other.godinaProizvodstvo;
        nabavna = other.nabavna;
    }
    Gitara & operator=(const Gitara &other)
    {
        if(this!=&other) //netreba/nemora
        {
            strcpy(tip,other.tip);
            strcpy(seriski,other.seriski);
            godinaProizvodstvo = other.godinaProizvodstvo;
            nabavna = other.nabavna;
        }
        return *this;
    }

    const char *getSeriski() const {
        return seriski;
    }

    double getNabavna() const {
        return nabavna;
    }

    int getGodina() const {
        return godinaProizvodstvo;
    }

    const char *getTip() const {
        return tip;
    }

    bool daliIsti(const Gitara &other)
    {
        return strcmp(seriski,other.seriski);
    }

    void pecati()
    {
        cout<<seriski<<" "<<tip<<" "<<nabavna<< endl;
    }

    //friend class Magacin;
};

class Magacin
{
    char ime[100];
    char lokacija[50];
    Gitara *gitari;
    int broj_gitari;
    int godina_otvaranje;

public:
    Magacin(char *ime=" ", char *lokacija=" ")
    {
        strcpy(this->ime,ime);
        strcpy(this->lokacija,lokacija);
    }


    /*Magacin() {
        strcpy(this->ime, "name");
        strcpy(this->lokacija, "location");
        this->gitari = nullptr;
        this->broj_gitari = this->godina_otvaranje = 0;
    }
    Magacin(char *ime, char *lokacija)
    {
        strcpy(this->ime,ime);
        strcpy(this->lokacija,lokacija);
        this->godina_otvaranje=2023;
        this->broj_gitari=0;
        gitari=new Gitara[broj_gitari];
    }

    Magacin(char *ime=" ", char *lokacija=" ", int godina_otvaranje=2020)
    {
        strcpy(this->ime,ime);
        strcpy(this->lokacija,lokacija);
        this->godina_otvaranje=godina_otvaranje;
        this->broj_gitari=0;
        gitari=new Gitara[broj_gitari];
    }

    Magacin(const Magacin &other)
    {
        strcpy(ime,other.ime);
        strcpy(lokacija,other.lokacija);
        godina_otvaranje=other.godina_otvaranje;
        broj_gitari=other.broj_gitari;
        gitari=new Gitara[other.broj_gitari];
        for(int i=0;i<other.broj_gitari;i++) //
        {
            gitari[i]=other.gitari[i];
        }
    }

    Magacin & operator = (const Magacin &other)
    {
        if(this!=&other)
        {
            delete [] gitari;
            strcpy(ime,other.ime);
            strcpy(lokacija,other.lokacija);
            godina_otvaranje=other.godina_otvaranje;
            broj_gitari=other.broj_gitari;
            gitari=new Gitara[other.broj_gitari];
            for(int i=0;i<other.broj_gitari;i++) //
            {
                gitari[i]=other.gitari[i];
            }
        }
        return *this;
    }*/

    double vrednost()
    {
        int suma=0;
        for(int i=0;i<broj_gitari;i++)
        {
            suma+=gitari[i].getNabavna();
        }
        return suma;
    }

    /*void dodadi(Gitara d)
    {
        Gitara *temp=new Gitara[broj_gitari+1];
        for(int i=0;i<broj_gitari;i++)
        {
            temp[i]=gitari[i];
        }

        delete [] gitari;
        gitari=temp;

        gitari[broj_gitari]=d;
        broj_gitari++;
    }*/

    void dodadi(Gitara d)
    {
        Gitara *temp=new Gitara[broj_gitari+1];
        for(int i=0;i<broj_gitari;i++)
        {
            temp[i]=gitari[i];
        }

        temp[broj_gitari]=d;
        broj_gitari++;

        delete [] gitari;
        gitari=temp;
    }













    /*void prodadi(Gitara p)
    {
        for(int i=0;i<broj_gitari;i++)
        {
            if(p.daliIsti(gitari[i]))
            {
                for(int j=i;j<broj_gitari;j++)
                    gitari[j]=gitari[j+1];
            }
        }
        broj_gitari--;

        Gitara *novoGitari = new Gitara[broj_gitari];
        for (int i = 0; i < broj_gitari; i++) {
            novoGitari[i] = gitari[i];
        }
        gitari = novoGitari;
    }*/

    void prodadi(Gitara p)
    {
        int za_trganje=0;
        for(int i=0;i<broj_gitari;i++)
        {
            if(p.daliIsti(gitari[i]))
                za_trganje++;
        }


        Gitara *temp=new Gitara[broj_gitari-za_trganje];
        int j=0;
        for(int i=0;i<broj_gitari;i++)
        {
            if(!p.daliIsti(gitari[i]))
            {
                temp[j]=gitari[i];
                j++;
            }
        }
        delete [] gitari;
        gitari=temp;
        broj_gitari-=za_trganje;
    }

    void print_magacin()
    {
        cout<<broj_gitari<<endl;
        for(int i=0;i<broj_gitari;i++)
            gitari[i].pecati();
    }

    void pecati(bool daliNovi)
    {
        cout<<ime<<" "<<lokacija<<endl;
        if(daliNovi)
        {
            for(int i=0;i<broj_gitari;i++)
            {
                if(gitari[i].getGodina()>godina_otvaranje)
                    gitari[i].pecati();
            }
        }
        else
        {
            for(int i=0;i<broj_gitari;i++)
                gitari[i].pecati();
        }
    }
};

int main() {
    Gitara g1("zicana", "2356", 2023, 20000);
    Gitara g2("elektricna", "5565", 2020, 80000);
    g1.pecati();
    g2.pecati();

    Magacin m;
    m.print_magacin();

    m.dodadi(g1);
    m.print_magacin();

    m.dodadi(g2);
    m.print_magacin();

    m.prodadi(g2);
    m.print_magacin();
}
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

enum Tip{LINUX,UNIX,WINDOWS};

class OperativenSistem
{
    char *ime;
    float verzija;
    Tip tip;
    float golemina;

    void copy(const OperativenSistem & other)
    {
        ime=new char[strlen(other.ime)+1];
        strcpy(ime,other.ime);
        verzija=other.verzija;
        tip=other.tip;
        golemina=other.golemina;
    }
public:
    OperativenSistem(char *ime=" ", float verzija=0.0, Tip tip=Tip(0), float golemina=0.0)
    {
        this->ime=new char[strlen(ime)+1];
        strcpy(this->ime,ime);
        this->verzija=verzija;
        this->tip=tip;
        this->golemina=golemina;
    }

    OperativenSistem(const OperativenSistem & other)
    {
        copy(other);
    }

    OperativenSistem & operator = (const OperativenSistem & other)
    {
        if(this!=&other)
        {
            delete [] ime;
            copy(other);
        }
        return *this;
    }

    ~OperativenSistem()
    {
        delete [] ime;
    }

    void pecati()
    {
        cout<<"Ime: "<<ime<<" Verzija: "<<verzija<<" Tip: "<<tip<<" Golemina:"<<golemina<<"GB"<<endl;
    }

    bool ednakviSe(const OperativenSistem &os)
    {
        if(strcmp(ime,os.ime)==0 && verzija==os.verzija && tip==os.tip && golemina==os.golemina)
            return true;
        else
            return false;
    }

    int sporediVerzija(const OperativenSistem &os)
    {
        if(verzija==os.verzija)
            return 0; //
        else if(os.verzija>verzija)
            return -1;
        else
            return 1;
    }

    bool istaFamilija(const OperativenSistem &sporedba)
    {
        if(strcmp(ime,sporedba.ime)==0 && tip==sporedba.tip)
            return true;
        else
            return false;
    }


};
class Repozitorium
{
    char ime[20];
    OperativenSistem *sistemi;
    int br_sistemi;


    void copy(const Repozitorium & other)
    {
        strcpy(ime,other.ime);
        br_sistemi=other.br_sistemi;
        sistemi=new OperativenSistem[other.br_sistemi];
        for(int i=0;i<br_sistemi;i++)
        {
            sistemi[i]=other.sistemi[i];
        }
    }

public:
    Repozitorium(const char *ime=" ")
    {
        strcpy(this->ime,ime);
        this->br_sistemi=0;
        sistemi=new OperativenSistem[br_sistemi];
    }

    Repozitorium(const Repozitorium & other)
    {
        copy(other);
    }

    Repozitorium & operator = (const Repozitorium & other)
    {
        if(this!=&other)
        {
            delete [] sistemi;
            copy(other);
        }
        return *this;
    }

    ~Repozitorium()
    {
        delete [] sistemi;
    }

    void pecatiOperativniSistemi()
    {
        cout<<"Repozitorium: "<<ime<<endl;
        for(int i=0;i<br_sistemi;i++)
        {
            sistemi[i].pecati();
        }
    }

    void izbrishi(const OperativenSistem &operativenSistem)
    {
        int brojac_za_brisenje=0;
        for(int i=0;i<br_sistemi;i++)
        {
            if(sistemi[i].ednakviSe(operativenSistem))
                brojac_za_brisenje++;
        }

        OperativenSistem *temp=new OperativenSistem[br_sistemi-brojac_za_brisenje];
        int j=0;
        for(int i=0;i<br_sistemi;i++)
        {
            if(!sistemi[i].ednakviSe(operativenSistem)) //////
            {
                temp[j]=sistemi[i];
                j++;
            }
        }

        br_sistemi-=brojac_za_brisenje;

        delete [] sistemi;
        sistemi=new OperativenSistem[br_sistemi]; //
        sistemi=temp;
    }

    void dodadi1(const OperativenSistem &nov)
    {
        bool flag = true;
        for (int i = 0; i < br_sistemi; i++) {
            if (sistemi[i].ednakviSe(nov) && sistemi[i].sporediVerzija(nov)==-1)
            {
                sistemi[i]=nov;
                flag = false;
            }
        }
        if(flag)
        {
            OperativenSistem *temp = new OperativenSistem [br_sistemi+1];
            for (int i = 0; i < br_sistemi; i++)
            {
                temp[i] = sistemi[i];
            }
            temp[br_sistemi] = nov;
            br_sistemi++;


            delete[] sistemi;
            sistemi = temp;
        }
    }






    void dodadi(const OperativenSistem &nov)
    {
        OperativenSistem *temp=new OperativenSistem[br_sistemi+1];
        for(int i=0;i<br_sistemi;i++)
        {
            temp[i]=sistemi[i];
        }

        bool klaeno= false;

        for(int i=0;i<br_sistemi;i++)
        {
            if(temp[i].istaFamilija(nov) && temp[i].sporediVerzija(nov)==-1)
            {
                temp[i]=nov;
                klaeno=true;
            }
        }

        if(!klaeno)
        {
            temp[br_sistemi]=nov;
            br_sistemi++;
        }

        delete [] sistemi;
        sistemi=new OperativenSistem[br_sistemi]; //
        sistemi=temp;
    }
};

int main() {
    char repoName[20];
    cin>>repoName;
    Repozitorium repozitorium=Repozitorium(repoName);
    int brojOperativniSistemi = 0;
    cin>>brojOperativniSistemi;
    char ime[20];
    float verzija;
    int tip;
    float golemina;
    for (int i = 0; i<brojOperativniSistemi; i++){
        cin>>ime;
        cin>>verzija;
        cin>>tip;
        cin>>golemina;
        OperativenSistem os = OperativenSistem(ime, verzija, (Tip)tip, golemina);
        repozitorium.dodadi(os);
    }

    repozitorium.pecatiOperativniSistemi();
    cin>>ime;
    cin>>verzija;
    cin>>tip;
    cin>>golemina;
    OperativenSistem os = OperativenSistem(ime, verzija, (Tip)tip, golemina);
    cout<<"=====Brishenje na operativen sistem====="<<endl;
    repozitorium.izbrishi(os);
    repozitorium.pecatiOperativniSistemi();
    return 0;
}
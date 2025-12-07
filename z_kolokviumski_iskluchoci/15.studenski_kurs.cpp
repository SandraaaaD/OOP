#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <string>
using namespace std;

class BadInputException
{
public:
    void message()
    {
        cout<<"Greshna opisna ocenka"<<endl;
    }
};

void brishenje(char zbor[])
{
    for(int i=0;i< strlen(zbor);i++)
    {
        if(!isalpha(zbor[i]))
        {
            for(int j=i;j< strlen(zbor);j++)
            {
                zbor[j]=zbor[j+1];
            }
            i--;
        }
    }
}

class StudentKurs{
protected:
    char ime[30];
    int ocenka;
    bool daliUsno; //////
    static int MAX;
    static int MINOCENKA;

public:
    StudentKurs(char* ime="",int finalenIspit=0){
        strcpy(this->ime,ime);
        this->ocenka=finalenIspit;
        this->daliUsno=false;
    }

    static void setMAX(int m)
    {
        MAX=m;
    }

    virtual int ocenk()
    {
        return ocenka;

    }

    friend ostream & operator << (ostream & out,StudentKurs k)
    {
        return out<<k.ime<<" --- "<<k.ocenk()<<endl;
    }

    bool getDaliUsno()
    {
        return daliUsno;
    }

    void setOcenka(int o)
    {
        ocenka=o;
    }

    static int getMinocenka()
    {
        return MINOCENKA;
    }

    const char *getIme()
    {
        return ime;
    }
};

int StudentKurs::MAX=10;
int StudentKurs::MINOCENKA=6;





class StudentKursUsno :public StudentKurs
{
    char *opisna_ocenka;
public:
    StudentKursUsno(char *ime="", int finalenIspit=0) : StudentKurs(ime, finalenIspit)
    {
        daliUsno=true; ///////////////////////vidi
    }

    virtual int ocenk()
    {
        int otc=StudentKurs::ocenk();
        if(strcmp(opisna_ocenka,"odlicen")==0)
            otc+=2;
        else if(strcmp(opisna_ocenka,"dobro")==0)
            otc+=1;
        else if(strcmp(opisna_ocenka,"losho")==0)
            otc-=1;
        return otc;
    }

    StudentKursUsno & operator +=(char * o)
    {
        for(int i=0;i< strlen(o);i++)
        {
            if(!isalpha(o[i]))
            {
                throw BadInputException();
            }
        }
        this->opisna_ocenka=new char [strlen(o)+1];
        strcpy(this->opisna_ocenka,o);
        return *this;
    }


};


class KursFakultet{
private:
    char naziv[30];
    StudentKurs *studenti[20];
    int broj;

public:
    KursFakultet(char *naziv, StudentKurs** studenti,int broj ){
        strcpy(this->naziv,naziv);
        for (int i=0;i<broj;i++){
            //ako studentot ima usno isprashuvanje
            if (studenti[i]->getDaliUsno()){ /////////////
                this->studenti[i]=new StudentKursUsno(*dynamic_cast<StudentKursUsno*>(studenti[i]));
            }
            else this->studenti[i]=new StudentKurs(*studenti[i]);
        }
        this->broj=broj;
    }
    ~KursFakultet(){
        for (int i=0;i<broj;i++) delete studenti[i];
    }

    void pecatiStudenti()
    {
        cout<<"Kursot "<<naziv<<" go polozile:"<<endl;
        for (int i=0;i<broj;i++)
        {
            if(studenti[i]->ocenk()>=studenti[i]->getMinocenka())
                cout<<studenti[i];
        }
    }

    void postaviOpisnaOcenka(char * ime, char* opisnaOcenka)
    {
        for(int i=0;i<broj;i++)
        {
            if(strcmp(studenti[i]->getIme(),ime)==0)
            {
                try
                {
                    studenti[i]+=*opisnaOcenka;
                }
                catch (BadInputException & b)
                {
                    b.message();
                }
            }

        }
    }
};

int main(){

    StudentKurs **niza;
    int n,m,ocenka;
    char ime[30],opisna[10];
    bool daliUsno;
    cin>>n;
    niza=new StudentKurs*[n];
    for (int i=0;i<n;i++){
        cin>>ime;
        cin>>ocenka;
        cin>>daliUsno;
        if (!daliUsno)
            niza[i]=new StudentKurs(ime,ocenka);
        else
            niza[i]=new StudentKursUsno(ime,ocenka);
    }

    KursFakultet programiranje("OOP",niza,n);
    for (int i=0;i<n;i++) delete niza[i];
    delete [] niza;
    cin>>m;

    for (int i=0;i<m;i++){
        cin>>ime>>opisna;
        programiranje.postaviOpisnaOcenka(ime,opisna);
        /*try {

        }
        catch (BadInputException & b)
        {
            b.message();
        }*/

    }

    StudentKurs::setMAX(9);

    programiranje.pecatiStudenti();

}

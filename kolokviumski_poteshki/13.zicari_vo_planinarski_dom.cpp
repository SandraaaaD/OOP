#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;


char chars[] = {'A', 'B', 'C', 'D', 'E'};

class Zichara
{
    char *mesto;
    int cena;

    void copy(const Zichara & other)
    {
        mesto=new char[strlen(other.mesto)+1];
        strcpy(mesto,other.mesto);
        cena=other.cena;
    }
public:
    Zichara(char *mesto="Bitola", int cena=100)
    {
        this->mesto=new char[strlen(mesto)+1];
        strcpy(this->mesto,mesto);
        this->cena=cena;
    }

    Zichara(const Zichara & other)
    {
        copy(other);
    }

    Zichara & operator =(const Zichara & other)
    {
        if(this!=&other)
        {
            delete [] mesto;
            copy(other);
        }
        return *this;
    }

    ~Zichara()
    {
        delete [] mesto;
    }

    int getCena() const {
        return cena;
    }
};

class PlaninarskiDom
{
    char ime[15];
    int ceni[2];
    char klasa;
    bool zicara_dali_ima;
    Zichara zichara;
    static bool PECATI;

    void copy(const PlaninarskiDom & other)
    {
        strcpy(ime, other.ime);
        for(int i=0;i<2;i++)
        {
            ceni[i] = other.ceni[i];
        }
        klasa = other.klasa;
        zicara_dali_ima = other.zicara_dali_ima;
        //this->zichara = other.zichara; //zapishi
    }
public:
    PlaninarskiDom()
    {
        strcpy(this->ime, "dom");
        for(int i=0;i<2;i++)
        {
            this->ceni[i]=0;
        }
        this->klasa = 'F';
        this->zicara_dali_ima = false;
        //this->zichara = nullptr;
    }

    PlaninarskiDom(char* ime, const int* ceni, char klasa)
    {
        strcpy(this->ime, ime);
        for(int i = 0; i < 2; i++) {
            this->ceni[i] = ceni[i];
        }
        this->klasa = klasa;
        this->zicara_dali_ima = false;
        //this->zichara = nullptr; //zapishi
    }

    PlaninarskiDom(const PlaninarskiDom & other)
    {
        copy(other);
    }

    PlaninarskiDom & operator = (const PlaninarskiDom & other)
    {
        if(this!=&other)
        {
            copy(other);
        }
        return *this;
    }

    void setZichara(const Zichara &zichara) ///
    {
        this->zichara=zichara;
        zicara_dali_ima = true;
    }

    bool operator <=(char c)
    {
        /*int indeks_nasha;
        int indeks_c;
        for(int i=0;i<5;i++)
        {
            if(klasa==chars[i])
            {
                indeks_nasha=i;
            }

            if(c==chars[i])
                indeks_c=i;
        }

        return (indeks_nasha <= indeks_c);*/
        return (klasa <= c);
    }

    PlaninarskiDom & operator --()
    {
        bool e= false;
        int ind;
        for(int i=0;i<5;i++)
        {
            if(klasa==chars[i])
            {
                ind=i;
                e= true;
            }
        }
        if(e)
        {
            klasa=chars[ind+1];
        }
        return *this;
    }

    void presmetajDnevenPrestoj(int den,int mesec,int &cena)
    {
        cena=0;
        if(den<0 || den>31 || mesec<0 || mesec>12)
        {
            cout<<"Mesecot ili denot e greshno vnesen!";
            PECATI= false;
        }
        else
        {
            PECATI= true;
            if(mesec>=4 && mesec<=9)
                cena+=ceni[0];
            else
                cena+=ceni[1];

            if(zicara_dali_ima)
                cena+=zichara.getCena();
        }
    }


    friend ostream & operator << (ostream & out,const PlaninarskiDom planinarskiDom)
    {
        if(PECATI)
        {
            out<<"Informacii za PlaninarskiDomot:"<<endl;
            out<<planinarskiDom.ime<<" klasa:"<<planinarskiDom.klasa<<" ";
            if(planinarskiDom.zicara_dali_ima)
                out<<"so Zichara"<<endl;
        }
        return out;
    }
};

int main(){

    PlaninarskiDom p; //креирање на нов објект од класата планинарски дом

    //во следниот дел се вчитуваат информации за планинарскиот дом
    char imePlaninarskiDom[15],mestoZichara[30],klasa;
    int ceni[12];
    int dnevnakartaZichara;
    bool daliZichara;
    cin>>imePlaninarskiDom;
    for (int i=0;i<2;i++) cin>>ceni[i];
    cin>>klasa;
    cin>>daliZichara;

    //во следниот дел се внесуваат информации и за жичарата ако постои
    if (daliZichara) {
        cin>>mestoZichara>>dnevnakartaZichara;
        PlaninarskiDom pom(imePlaninarskiDom,ceni,klasa);
        Zichara r(mestoZichara,dnevnakartaZichara);
        pom.setZichara(r);
        p=pom;
    }
    else{
        PlaninarskiDom *pok=new PlaninarskiDom(imePlaninarskiDom,ceni,klasa);
        p=*pok;
    }

    //се намалува класата на планинарскиот дом за 2
    --p;
    --p;

    int cena;
    int den,mesec;
    cin>>den>>mesec;
    try{
        p.presmetajDnevenPrestoj(den,mesec,cena); //тука се користи функцијата presmetajDnevenPrestoj
        cout<<"Informacii za PlaninarskiDomot:"<<endl;
        cout<<p;
        if (p<='D')
            cout<<"Planinarskiot dom za koj se vneseni informaciite ima klasa poniska ili ista so D\n";

        cout<<"Cenata za "<<den<<"."<<mesec<<" e "<<cena; //се печати цената за дадениот ден и месец
    }
    catch (int){
        cout<<"Mesecot ili denot e greshno vnesen!";
    }
}
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class FudblaskaEkipa
{
protected:
    char ime_trener[100];
    int niza[10];
public:
    FudblaskaEkipa(char *ime_trener,int niza[])
    {
        strcpy(this->ime_trener,ime_trener);
        for(int i=0;i<10;i++)
            this->niza[i]=niza[i];
    }

    virtual double uspeh()=0;

    bool operator > (FudblaskaEkipa & other)
    {
        return uspeh()>other.uspeh();
    }


    FudblaskaEkipa & operator += (int n)
    {
        for(int i=9;i>0;i--) //ne =
        {
            niza[i]=niza[i-1];
        }

        niza[0]=n;
        return *this;
    }

    friend ostream & out (ostream & out,FudblaskaEkipa & k)
    {
        out<<k.ime_trener<<endl;
        out<<k.uspeh()<<endl;
        return out;
    }

    friend ostream & operator << (ostream & out,FudblaskaEkipa & k)
    {
        return out;
    }

};

class Klub :public FudblaskaEkipa
{
    char ime_klub[100];
    int br_tituli;
public:
    Klub(char *ime_trener,int niza[], char *ime_klub, int br_tituli) : FudblaskaEkipa(ime_trener,niza)
    {
        strcpy(this->ime_klub,ime_klub);
        this->br_tituli=br_tituli;
    }

    virtual double uspeh()
    {
        int suma_golovi=0;
        for(int i=0;i<10;i++) //ne =
        {
            suma_golovi+=niza[i];
        }

        return suma_golovi*3 + br_tituli*1000;
    }

    friend ostream & operator << (ostream & out,Klub & k)
    {
        out<<k.ime_klub<<endl;
        out<<k.ime_trener<<endl;
        out<<k.uspeh()<<endl;
        return out;
    }

};

class Reprezentacija :public FudblaskaEkipa
{
    char ime_drzhava[100];
    int br_meg_nastapi;
public:
    Reprezentacija(char *ime_trener,int niza[], char *ime_drzhava, int br_meg_nastapi) : FudblaskaEkipa(ime_trener,niza)
    {
        strcpy(this->ime_drzhava,ime_drzhava);
        this->br_meg_nastapi=br_meg_nastapi;
    }

    virtual double uspeh()
    {
        int suma_golovi=0;
        for(int i=0;i<10;i++) //ne =
        {
            suma_golovi+=niza[i];
        }

        return suma_golovi*3 + br_meg_nastapi*50;

    }

    friend ostream & operator << (ostream & out,Reprezentacija & k)
    {
        out<<k.ime_drzhava<<endl;
        out<<k.ime_trener<<endl;
        out<<k.uspeh()<<endl;
        return out;
    }

};


void najdobarTrener(FudblaskaEkipa **ekipi,int n)
{
    int indeks_najdobra=0;
    for(int i=1;i<n;i++)
    {
        if(*ekipi[i]>*ekipi[indeks_najdobra])
            indeks_najdobra=i;
    }

    Klub * casted_klub=dynamic_cast<Klub *>(ekipi[indeks_najdobra]);
    Reprezentacija * casted_reprezentacija=dynamic_cast<Reprezentacija *>(ekipi[indeks_najdobra]);
    if(casted_klub)
        cout<<*casted_klub;
    else
        cout<<*casted_reprezentacija;
}

int main() {
    int n;
    cin >> n;
    FudblaskaEkipa **ekipi = new FudblaskaEkipa *[n];
    char coach[100];
    int goals[10];
    char x[100];
    int tg;
    for (int i = 0; i < n; ++i) {
        int type;
        cin >> type;
        cin.getline(coach, 100);
        cin.getline(coach, 100);
        for (int j = 0; j < 10; ++j) {
            cin >> goals[j];
        }
        cin.getline(x, 100);
        cin.getline(x, 100);
        cin >> tg;
        if (type == 0) {
            ekipi[i] = new Klub(coach, goals, x, tg);
        } else if (type == 1) {
            ekipi[i] = new Reprezentacija(coach, goals, x, tg);
        }
    }
    cout << "===== SITE EKIPI =====" << endl;
    for (int i = 0; i < n; ++i) {
        cout << *ekipi[i];
    }
    cout << "===== DODADI GOLOVI =====" << endl;
    for (int i = 0; i < n; ++i) {
        int p;
        cin >> p;
        cout << "dodavam golovi: " << p << endl;
        *ekipi[i] += p;
    }
    cout << "===== SITE EKIPI =====" << endl;
    for (int i = 0; i < n; ++i) {
        cout << *ekipi[i];
    }
    cout << "===== NAJDOBAR TRENER =====" << endl;
    najdobarTrener(ekipi, n);
    for (int i = 0; i < n; ++i) {
        delete ekipi[i];
    }
    delete [] ekipi;
    return 0;
}
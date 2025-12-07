#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Delo
{
    char ime[50];
    int godina;
    char poteklo[50];
public:
    Delo(char *ime="", int godina=0, char *poteklo="")
    {
        strcpy(this->ime,ime);
        this->godina=godina;
        strcpy(this->poteklo,poteklo);
    }

    bool operator == (Delo & delo)
    {
        return strcmp(ime,delo.ime)==0;
    }

    int getGodina() const {
        return godina;
    }

    const char *getPoteklo() const {
        return poteklo;
    }

    const char *getIme() const {
        return ime;
    }
};

class Pretstava
{
protected:
    Delo delo;
    int prodadeni_karti;
    char data[15];
public:
    Pretstava()
    {
        prodadeni_karti=0;
        strcpy(data," ");
    }
    Pretstava(Delo delo, int prodadeni_karti, char *data)
    {
        this->delo=delo;
        this->prodadeni_karti=prodadeni_karti;
        strcpy(this->data,data);
    }

    virtual int cena()
    {
        int M,N;
        if(delo.getGodina()>=1900 && delo.getGodina()<=2100)
            M=50;
        else if(delo.getGodina()>=1800 && delo.getGodina()<=1900)
            M=75;
        else
            M=100;

        if(strcmp(delo.getPoteklo(),"Italija")==0)
            N=100;
        else if(strcmp(delo.getPoteklo(),"Rusija")==0)
            N=150;
        else
            N=80;

        return M+N;
    }

    Delo &getDelo(){
        return delo;
    }

    int getProdadeniKarti() const {
        return prodadeni_karti;
    }

};

class Opera :public Pretstava
{
public:
    Opera()
    {
        prodadeni_karti=0;
        strcpy(data," ");
    }

    Opera(Delo delo, int prodadeniKarti, char *data) : Pretstava(delo, prodadeniKarti, data) //vidi dali so & treba deloto //netreba
    {

    }




};

class Balet :public Pretstava
{
    static int dodatok_cena;
public:
    Balet()
    {
        prodadeni_karti=0;
        strcpy(data," ");
        dodatok_cena=150;
    }

    Balet(Delo delo, int prodadeniKarti, char *data) : Pretstava(delo, prodadeniKarti, data) //vidi dali so 7 treba deloto
    {

    }

    static void setCenaBalet(int cenaBalet)
    {
        dodatok_cena=cenaBalet;
    }

    virtual int cena()
    {
        return Pretstava::cena()+dodatok_cena;
    }



};

int Balet::dodatok_cena = 150; //vidi so ova

int prihod(Pretstava **pretstavi,int n)
{
    int suma=0;
    for(int i=0;i<n;i++)
    {
        suma+=pretstavi[i]->cena()*pretstavi[i]->getProdadeniKarti();
    }
    return suma;
}

int brojPretstaviNaDelo(Pretstava **pretstavi,int n,Delo & d)
{
    int brojac=0;
    for(int i=0;i<n;i++)
    {
        if(pretstavi[i]->getDelo()==d)
            brojac++;
    }
    return brojac;
}

Delo readDelo(){
    char ime[50];
    int godina;
    char zemja[50];
    cin>>ime>>godina>>zemja;
    return Delo(ime,godina,zemja);
}
//citanje na pretstava
Pretstava* readPretstava(){
    int tip; //0 za Balet , 1 za Opera
    cin>>tip;
    Delo d=readDelo();
    int brojProdadeni;
    char data[15];
    cin>>brojProdadeni>>data;
    if (tip==0)  return new Balet(d,brojProdadeni,data);
    else return new Opera(d,brojProdadeni,data);
}
int main() {
    int test_case;
    cin >> test_case;

    switch (test_case) {
        case 1:
            //Testiranje na klasite Opera i Balet
        {
            cout << "======TEST CASE 1=======" << endl;
            Pretstava *p1 = readPretstava();
            cout << p1->getDelo().getIme() << endl;
            Pretstava *p2 = readPretstava();
            cout << p2->getDelo().getIme() << endl;
        }
            break;

        case 2:
            //Testiranje na  klasite Opera i Balet so cena
        {
            cout << "======TEST CASE 2=======" << endl;
            Pretstava *p1 = readPretstava();
            cout << p1->cena() << endl;
            Pretstava *p2 = readPretstava();
            cout << p2->cena() << endl;
        }
            break;

        case 3:
            //Testiranje na operator ==
        {
            cout << "======TEST CASE 3=======" << endl;
            Delo f1 = readDelo();
            Delo f2 = readDelo();
            Delo f3 = readDelo();

            if (f1 == f2) cout << "Isti se" << endl; else cout << "Ne se isti" << endl;
            if (f1 == f3) cout << "Isti se" << endl; else cout << "Ne se isti" << endl;

        }
            break;

        case 4:
            //testiranje na funkcijata prihod
        {
            cout<<"======TEST CASE 4======="<<endl;
            int n;
            cin>>n;
            Pretstava **pole=new Pretstava*[n];
            for (int i=0;i<n;i++){
                pole[i]=readPretstava();

            }
            cout<<prihod(pole,n);
        }break;

        case 5:
            //testiranje na prihod so izmena na cena za 3d proekcii
        {
            cout<<"======TEST CASE 5======="<<endl;
            int cenaBalet;
            cin>>cenaBalet;
            Balet::setCenaBalet(cenaBalet);
            int n;
            cin>>n;
            Pretstava **pole=new Pretstava*[n];
            for (int i=0;i<n;i++){
                pole[i]=readPretstava();
            }
            cout<<prihod(pole,n);
        }break;

        case 6:
            //testiranje na brojPretstaviNaDelo
        {
            cout<<"======TEST CASE 6======="<<endl;
            int n;
            cin>>n;
            Pretstava **pole=new Pretstava*[n];
            for (int i=0;i<n;i++){
                pole[i]=readPretstava();
            }

            Delo f=readDelo();
            cout<<brojPretstaviNaDelo(pole,n,f);
        }break;



    }
}
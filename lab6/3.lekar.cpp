#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Lekar
{
protected:
    int faksimil;
    char ime[100];
    char prezime[100];
    double pochetna_plata;
public:
    Lekar(int faksimil=5252, char *ime=" ", char *prezime=" ", double pochetna_plata=5)
    {
        this->faksimil=faksimil;
        strcpy(this->ime,ime);
        strcpy(this->prezime,prezime);
        this->pochetna_plata=pochetna_plata;
    }

    Lekar(const Lekar & other)
    {
        this->faksimil=other.faksimil;
        strcpy(this->ime,other.ime);
        strcpy(this->prezime,other.prezime);
        this->pochetna_plata=other.pochetna_plata;
    }

    void pecati()
    {
        cout<<faksimil<<":"<<ime<<" "<<prezime<<endl;
    }

    double plata()
    {
        return pochetna_plata;
    }
};

class MaticenLekar :public Lekar
{
private:
    int br_pacienti;
    float *kotizacii;
public:
    MaticenLekar()
    {
        faksimil=5252;
        strcpy(ime," ");
        strcpy(prezime," ");
        pochetna_plata=5;
        br_pacienti=10;
        kotizacii=new float[br_pacienti];
        for(int i=0;i<br_pacienti;i++)
            kotizacii[i]=0;
    }
    MaticenLekar(int faksimil, char *ime, char *prezime, double pochetna_plata, int br_pacienti, float *kotizacii) : Lekar(faksimil,ime,prezime,pochetna_plata)
    {
        this->br_pacienti=br_pacienti;
        kotizacii=new float[br_pacienti];
        for(int i=0;i<br_pacienti;i++)
            this->kotizacii[i]=kotizacii[i];
    }

    MaticenLekar(const Lekar &other, int br_pacienti, float *kotizacii) : Lekar(other)
    {
        this->br_pacienti=br_pacienti;
        kotizacii=new float[br_pacienti];
        for(int i=0;i<br_pacienti;i++)
            this->kotizacii[i]=kotizacii[i];
    }

    MaticenLekar(const MaticenLekar & other) : Lekar(other)
    {
        this->br_pacienti=other.br_pacienti;
        kotizacii=new float[other.br_pacienti];
        for(int i=0;i<other.br_pacienti;i++)
            this->kotizacii[i]=other.kotizacii[i];
    }

    float prosek()
    {
        float suma=0;
        for(int i=0;i<br_pacienti;i++)
            suma+=kotizacii[i];
        return suma/float(br_pacienti);
    }

    void pecati()
    {
        Lekar::pecati();
        cout<<prosek()<<endl;
    }

    double plata()
    {
        return Lekar::plata()+(prosek()*30/100);
    }
};

int main()
{
    /*Lekar l(666,"Jane","Janevski",80000);
    l.pecati();

    int br_pacienti;
    cin>>br_pacienti;

    float kotizacii[100];
    for(int i=0;i<br_pacienti;i++)
        cin>>kotizacii[i];

    MaticenLekar m(666,"Jane","Janevski",80000,br_pacienti,kotizacii); //proba so arg
    m.pecati();
    cout<<m.plata();
    return 0;*/
    int n;
    cin>>n;
    int pacienti;
    double kotizacii[100];
    int faksimil;
    char ime [20];
    char prezime [20];
    double osnovnaPlata;

    Lekar * lekari = new Lekar [n];
    MaticenLekar * maticni = new MaticenLekar [n];

    for (int i=0;i<n;i++){
        cin >> faksimil >> ime >> prezime >> osnovnaPlata;
        lekari[i] = Lekar(faksimil,ime,prezime,osnovnaPlata);
    }

    for(int i=0;i<n;i++)
    {
        cin >> pacienti;
        for (int j=0;j<pacienti;j++)
            cin >> kotizacii[j];
        maticni[i]=MaticenLekar(lekari[i],pacienti,kotizacii);
    }

    int testCase;
    cin>>testCase;

    if (testCase==1){
        cout<<"===TESTIRANJE NA KLASATA LEKAR==="<<endl;
        for (int i=0;i<n;i++){
            lekari[i].pecati();
            cout<<"Osnovnata plata na gorenavedeniot lekar e: "<<lekari[i].plata()<<endl;
        }
    }
    else {
        cout<<"===TESTIRANJE NA KLASATA MATICENLEKAR==="<<endl;
        for (int i=0;i<n;i++){
            maticni[i].pecati();
            cout<<"Platata na gorenavedeniot maticen lekar e: "<<maticni[i].plata()<<endl;
        }
    }

    delete [] lekari;
    delete [] maticni;

    return 0;
}
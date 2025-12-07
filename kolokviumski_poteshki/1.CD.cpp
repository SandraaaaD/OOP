#include<iostream>
#include <cstring>
using namespace std;

enum tip{Pop,Rap,Rok};
class Pesna
{
    char *ime;
    int vremetraenje;
    tip tip_pesna;

    void copy(const Pesna & other)
    {
        ime=new char[strlen(other.ime)+1]; //dali this
        strcpy(ime,other.ime);
        vremetraenje=other.vremetraenje;
        tip_pesna=other.tip_pesna;
    }

public:
    Pesna(char *ime=" ",int vremetraenje=0,enum tip tip_pesna=Pop) //Tip(0)
    {
        this->ime=new char[strlen(ime)+1]; //this vazhno
        strcpy(this->ime,ime);
        this->vremetraenje=vremetraenje;
        this->tip_pesna=tip_pesna;
    }

    Pesna(const Pesna &other)
    {
        copy(other);
    }

    Pesna & operator = (const Pesna &other)
    {
        if(this!=&other)
        {
            delete [] ime;
            copy(other);
        }
        return *this;
    }

    void pecati()
    {
        cout<<"\""<<ime<<"\""<<vremetraenje<<"min"<<endl;
    }

    int getVremetraenje() const {
        return vremetraenje;
    }

    tip getTipPesna() const {
        return tip_pesna;
    }
};

class CD
{
    Pesna pesni[10];
    int br_pesni;
    int max_vremetraenje;

    void copy(const CD & other)
    {
        br_pesni=other.br_pesni;
        max_vremetraenje=other.max_vremetraenje;
        for(int i=0;i<other.br_pesni;i++)
            pesni[i]=other.pesni[i]; //redot
    }

public:
    CD(int br_pesni=10,int max_vremetraenje=20)
    {
        this->br_pesni=br_pesni;
        this->max_vremetraenje=max_vremetraenje;
        for(int i=0;i<br_pesni;i++)
            this->pesni[i]=pesni[i];
    }
/*
    CD() {
        this->br_pesni = 0;
    }

    CD(int vreme) {
        this->br_pesni = 0;
        this->max_vremetraenje = vreme;

*/

    CD(const CD &other)
    {
        copy(other);
    }

    CD & operator = (const CD &other)
    {
        if(this!=&other) //nemora oti nema dinamichko nishto
        {
            copy(other);
        }
        return *this;
    }


    void dodadiPesna (Pesna p)
    {
        int dodadeno_vreme=0;
        for(int i=0;i<br_pesni;i++)
            dodadeno_vreme+=pesni[i].getVremetraenje();
        if(br_pesni<10 && dodadeno_vreme+p.getVremetraenje()<max_vremetraenje) //p.getVremetraenje()<=max_vremetraenje-dodadeno_vreme
        {                                                                      //pazi uslovo tuka beshe prbolemot
            pesni[br_pesni]=p;
            br_pesni++;
        }
    }

    void print_cd()
    {
        cout<<br_pesni<<" "<<max_vremetraenje<<endl;
        for(int i=0;i<br_pesni;i++)
            pesni[i].pecati();
    }

    void pecatiPesniPoTip(tip t)
    {
        for(int i=0;i<br_pesni;i++)
        {
            if(pesni[i].getTipPesna()==t)
                pesni[i].pecati();
        }
    }


    Pesna getPesna(int i) {
        return pesni[i];
    }

    int getBroj() const {
        return br_pesni;
    }


};

int main()
{
    /*Pesna p("Angels",6,Pop);
    p.pecati();
    CD cd;
    cd.print_cd();
    cd.dodadiPesna(p);
    cd.print_cd();
    return 0;*/

    //se testira zadacata modularno
    int testCase;
    cin >> testCase;

    int n, minuti, kojtip;
    char ime[50];

    if(testCase == 1) {
        cout << "===== Testiranje na klasata Pesna ======" << endl;
        cin >> ime;
        cin >> minuti;
        cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
        Pesna p(ime,minuti,(tip)kojtip);
        p.pecati();
    } else if(testCase == 2) {
        cout << "===== Testiranje na klasata CD ======" << endl;
        CD omileno(20);
        cin>>n;
        for (int i=0;i<n;i++){
            cin >> ime;
            cin >> minuti;
            cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
            Pesna p(ime,minuti,(tip)kojtip);
            omileno.dodadiPesna(p);
        }
        for (int i=0; i<n; i++)
            (omileno.getPesna(i)).pecati(); //oti ->
    }
    else if(testCase == 3) {
        cout << "===== Testiranje na metodot dodadiPesna() od klasata CD ======" << endl;
        CD omileno(20);
        cin>>n;
        for (int i=0;i<n;i++){
            cin >> ime;
            cin >> minuti;
            cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
            Pesna p(ime,minuti,(tip)kojtip);
            omileno.dodadiPesna(p);
        }
        for (int i=0; i<omileno.getBroj(); i++)
            (omileno.getPesna(i)).pecati();
    }
    else if(testCase == 4) {
        cout << "===== Testiranje na metodot pecatiPesniPoTip() od klasata CD ======" << endl;
        CD omileno(20);
        cin>>n;
        for (int i=0;i<n;i++){
            cin >> ime;
            cin >> minuti;
            cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
            Pesna p(ime,minuti,(tip)kojtip);
            omileno.dodadiPesna(p);
        }
        cin>>kojtip;
        omileno.pecatiPesniPoTip((tip)kojtip);

    }
    else if(testCase == 5) {
        cout << "===== Testiranje na metodot pecatiPesniPoTip() od klasata CD ======" << endl;
        CD omileno(20);
        cin>>n;
        for (int i=0;i<n;i++){
            cin >> ime;
            cin >> minuti;
            cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
            Pesna p(ime,minuti,(tip)kojtip);
            omileno.dodadiPesna(p);
        }
        cin>>kojtip;
        omileno.pecatiPesniPoTip((tip)kojtip);

    }
    return 0;
}

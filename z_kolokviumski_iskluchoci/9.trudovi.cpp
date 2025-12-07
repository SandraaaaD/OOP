#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <string>
using namespace std;

enum Vid{C,J};
const char *vids[]={};


class Exception
{
public: // i enum i ova
    void message()
    {
        cout<<"Ne moze da se vnese dadeniot trud"<<endl;
    }
};



class Trud
{
    char vid;
    int godina_izdavanje;
public:
    Trud(char c='C', int godina_izdavanje=0)
    {
        this->vid=Vid(c);
        this->godina_izdavanje=godina_izdavanje;
    }

    char getVid(){
        return vid;
    }

    int getGodinaIzdavanje(){
        return godina_izdavanje;
    }

    friend istream & operator >> (istream & in,Trud & t)
    {
        cin>>t.vid>>t.godina_izdavanje;
        return in;
    }


};

class Student
{
protected:
    string ime;
    int indeks;
    int godina_upis;
    int *oceni_polozheni;
    int br_polozheni;

public:
    Student()
    {
        ime="";
        indeks=0;
        godina_upis=0;
        br_polozheni=0;
        oceni_polozheni=new int [br_polozheni]; //
    }
    Student(string ime, int indeks, int godina_upis, int *oceni_polozheni, int br_polozheni)
    {
        this->ime=ime;
        this->indeks=indeks;
        this->godina_upis=godina_upis;

        this->oceni_polozheni=new int [br_polozheni];
        for(int i=0;i<br_polozheni;i++)
            this->oceni_polozheni[i]=oceni_polozheni[i];

        this->br_polozheni=br_polozheni;
    }

    Student(const Student & other)
    {
        this->ime=other.ime;
        this->indeks=other.indeks;
        this->godina_upis=other.godina_upis;

        this->oceni_polozheni=new int [other.br_polozheni];
        for(int i=0;i<br_polozheni;i++)
            this->oceni_polozheni[i]=other.oceni_polozheni[i];

        this->br_polozheni=other.br_polozheni;
    }

    Student & operator ==(const Student & other)
    {
        if(this != & other)
        {
            this->ime=other.ime;
            this->indeks=other.indeks;
            this->godina_upis=other.godina_upis;

            this->oceni_polozheni=new int [other.br_polozheni];
            for(int i=0;i<br_polozheni;i++)
                this->oceni_polozheni[i]=other.oceni_polozheni[i];

            this->br_polozheni=other.br_polozheni;
        }
        return  *this;
    }



    virtual double rang()
    {
        double suma=0;
        for(int i=0;i<br_polozheni;i++)
            suma+=oceni_polozheni[i];

        return suma/double(br_polozheni);
    }

    friend ostream & operator << (ostream & out, Student &s)
    {
        out<<s.indeks<<" "<<s.ime<<" "<<s.godina_upis<<" "<<s.rang()<<endl;
        return out;
    }

    int getIndeks(){
        return indeks;
    }
};

class PhDStudent :public Student
{
    Trud * trudovi;
    int broj_trudovi;
    static int poeni_konf_C;
    static int poeni_spis_J;

public:
    PhDStudent(string ime, int indeks, int godina_upis, int *oceni_polozheni, int br_polozheni, Trud *trudovi,int broj_trudovi) : Student(ime, indeks, godina_upis, oceni_polozheni, br_polozheni)
    {
        this->trudovi=new Trud [broj_trudovi];
        for(int i=0;i<broj_trudovi;i++)
            this->trudovi[i]=trudovi[i];

        this->broj_trudovi=broj_trudovi;
    }

    double suma_trudovi()
    {
        int suma=0;
        for(int i=0;i<broj_trudovi;i++)
        {
            if(trudovi[i].getVid()=='c')
                suma+=poeni_konf_C;
            else if(trudovi[i].getVid()=='j')
                suma+=poeni_spis_J;
        }
        return suma;
    }

    double rang() override
    {
        return Student::rang()+suma_trudovi();
    }


    static void setTrudC(int g)
    {
        poeni_konf_C=g;
    }

    static void setTrudJ(int g)
    {
        poeni_spis_J=g;
    }

    PhDStudent & operator += (Trud &t)
    {
        if(t.getGodinaIzdavanje()<godina_upis)
            throw Exception();

        Trud * temp=new Trud[broj_trudovi+1];
        for(int i=0;i<broj_trudovi;i++)
            temp[i]=trudovi[i];

        temp[broj_trudovi]=t;
        broj_trudovi++;

        delete [] trudovi;
        trudovi=temp;

        return *this;

    }

};

int PhDStudent::poeni_konf_C=1;
int PhDStudent::poeni_spis_J=3;

int main(){
    int testCase;
    cin >> testCase;

    int god, indeks, n, god_tr, m, n_tr;
    int izbor; //0 za Student, 1 za PhDStudent
    char ime[30];
    int oceni[50];
    char tip;
    Trud trud[50];

    if (testCase == 1){
        cout << "===== Testiranje na klasite ======" << endl;
        cin >> ime;
        cin >> indeks;
        cin >> god;
        cin >> n;
        for (int j = 0; j < n; j++)
            cin >> oceni[j];
        Student s(ime, indeks, god, oceni, n);
        cout << s;

        cin >> ime;
        cin >> indeks;
        cin >> god;
        cin >> n;
        for (int j = 0; j < n; j++)
            cin >> oceni[j];
        cin >> n_tr;
        for (int j = 0; j < n_tr; j++){
            cin >> tip;
            cin >> god_tr;
            Trud t(tip, god_tr);
            trud[j] = t;
        }
        PhDStudent phd(ime, indeks, god, oceni, n, trud, n_tr);
        cout << phd;
    }
    if (testCase == 2){
        cout << "===== Testiranje na operatorot += ======" << endl;
        Student **niza;
        cin >> m;
        niza = new Student *[m];
        for (int i = 0; i<m; i++){
            cin >> izbor;
            cin >> ime;
            cin >> indeks;
            cin >> god;
            cin >> n;
            for (int j = 0; j < n; j++)
                cin >> oceni[j];

            if (izbor == 0){
                niza[i] = new Student(ime, indeks, god, oceni, n);
            }
            else{
                cin >> n_tr;
                for (int j = 0; j < n_tr; j++){
                    cin >> tip;
                    cin >> god_tr;
                    Trud t(tip, god_tr);
                    trud[j] = t;
                }
                niza[i] = new PhDStudent(ime, indeks, god, oceni, n, trud, n_tr);
            }
        }
        // pecatenje na site studenti
        cout << "\nLista na site studenti:\n";
        for (int i = 0; i < m; i++)
            cout << *niza[i];

        // dodavanje nov trud za PhD student spored indeks
        Trud t;
        cin >> indeks;
        cin >> t;

        // vmetnete go kodot za dodavanje nov trud so pomos na operatorot +=
        bool postoi= false;
        for(int i=0;i<n;i++)
        {
            PhDStudent * casted_phd=dynamic_cast<PhDStudent *>(niza[i]);
            if(casted_phd && casted_phd->getIndeks()==indeks)
            {
                try{
                    *casted_phd+=t;              //bez * ne raboti
                }
                catch (Exception & e)
                {
                    e.message();
                }
                postoi= true;
            }
        }

        if(!postoi)
            cout<<"Ne postoi PhD student so indeks " << indeks <<endl;


        // pecatenje na site studenti
        cout << "\nLista na site studenti:\n";
        for (int i = 0; i < m; i++)
            cout << *niza[i];
    }
    if (testCase == 3){
        cout << "===== Testiranje na operatorot += ======" << endl;
        Student **niza;
        cin >> m;
        niza = new Student *[m];
        for (int i = 0; i<m; i++){
            cin >> izbor;
            cin >> ime;
            cin >> indeks;
            cin >> god;
            cin >> n;
            for (int j = 0; j < n; j++)
                cin >> oceni[j];

            if (izbor == 0){
                niza[i] = new Student(ime, indeks, god, oceni, n);
            }
            else{
                cin >> n_tr;
                for (int j = 0; j < n_tr; j++){
                    cin >> tip;
                    cin >> god_tr;
                    Trud t(tip, god_tr);
                    trud[j] = t;
                }
                niza[i] = new PhDStudent(ime, indeks, god, oceni, n, trud, n_tr);
            }
        }
        // pecatenje na site studenti
        cout << "\nLista na site studenti:\n";
        for (int i = 0; i < m; i++)
            cout << *niza[i];

        // dodavanje nov trud za PhD student spored indeks
        Trud t;
        cin >> indeks;
        cin >> t;

        // vmetnete go kodot za dodavanje nov trud so pomos na operatorot += od Testcase 2
        bool postoi= false;
        for(int i=0;i<n;i++)
        {
            PhDStudent * casted_phd=dynamic_cast<PhDStudent *>(niza[i]);
            if(casted_phd && niza[i]->getIndeks()==indeks)
            {
                try{
                    *casted_phd+=t;              //bez * ne raboti
                }
                catch (Exception & e)
                {
                    e.message();
                }
                postoi= true;
            }
        }

        if(!postoi)
            cout<<"Ne postoi PhD student so indeks " << indeks <<endl;



        // pecatenje na site studenti
        cout << "\nLista na site studenti:\n";
        for (int i = 0; i < m; i++)
            cout << *niza[i];
    }
    if (testCase == 4){
        cout << "===== Testiranje na isklucoci ======" << endl;
        cin >> ime;
        cin >> indeks;
        cin >> god;
        cin >> n;
        for (int j = 0; j < n; j++)
            cin >> oceni[j];
        cin >> n_tr;
        for (int j = 0; j < n_tr; j++){
            cin >> tip;
            cin >> god_tr;
            Trud t(tip, god_tr);
            trud[j] = t;
        }

        PhDStudent phd(ime, indeks, god, oceni, n, trud, n_tr);
        cout << phd;
    }
    if (testCase == 5){
        cout << "===== Testiranje na isklucoci ======" << endl;
        Student **niza;
        cin >> m;
        niza = new Student *[m];
        for (int i = 0; i<m; i++){
            cin >> izbor;
            cin >> ime;
            cin >> indeks;
            cin >> god;
            cin >> n;
            for (int j = 0; j < n; j++)
                cin >> oceni[j];

            if (izbor == 0){
                niza[i] = new Student(ime, indeks, god, oceni, n);
            }
            else{
                cin >> n_tr;
                for (int j = 0; j < n_tr; j++){
                    cin >> tip;
                    cin >> god_tr;
                    Trud t(tip, god_tr);
                    trud[j] = t;
                }
                niza[i] = new PhDStudent(ime, indeks, god, oceni, n, trud, n_tr);
            }
        }
        // pecatenje na site studenti
        cout << "\nLista na site studenti:\n";
        for (int i = 0; i < m; i++)
            cout << *niza[i];

        // dodavanje nov trud za PhD student spored indeks
        Trud t;
        cin >> indeks;
        cin >> t;

        // vmetnete go kodot za dodavanje nov trud so pomos na operatorot += i spravete se so isklucokot
        bool postoi= false;
        for(int i=0;i<n;i++)
        {
            PhDStudent * casted_phd=dynamic_cast<PhDStudent *>(niza[i]);
            if(casted_phd && niza[i]->getIndeks()==indeks)
            {
                try{
                    *casted_phd+=t;              //bez * ne raboti
                }
                catch (Exception & e)
                {
                    e.message();
                }
                postoi= true;
            }
        }

        if(!postoi)
            cout<<"Ne postoi PhD student so indeks " << indeks <<endl;


        // pecatenje na site studenti
        cout << "\nLista na site studenti:\n";
        for (int i = 0; i < m; i++)
            cout << *niza[i];
    }
    if (testCase == 6){
        cout << "===== Testiranje na static clenovi ======" << endl;
        Student **niza;
        cin >> m;
        niza = new Student *[m];
        for (int i = 0; i<m; i++){
            cin >> izbor;
            cin >> ime;
            cin >> indeks;
            cin >> god;
            cin >> n;
            for (int j = 0; j < n; j++)
                cin >> oceni[j];

            if (izbor == 0){
                niza[i] = new Student(ime, indeks, god, oceni, n);
            }
            else{
                cin >> n_tr;
                for (int j = 0; j < n_tr; j++){
                    cin >> tip;
                    cin >> god_tr;
                    Trud t(tip, god_tr);
                    trud[j] = t;
                }
                niza[i] = new PhDStudent(ime, indeks, god, oceni, n, trud, n_tr);
            }
        }
        // pecatenje na site studenti
        cout << "\nLista na site studenti:\n";
        for (int i = 0; i < m; i++)
            cout << *niza[i];

        int conf, journal;
        cin >> conf;
        cin >> journal;

        //postavete gi soodvetnite vrednosti za statickite promenlivi //!!!!!!!!!!!!!!!!!
        PhDStudent::setTrudC(conf);
        PhDStudent::setTrudJ(journal);

        // pecatenje na site studenti
        cout << "\nLista na site studenti:\n";
        for (int i = 0; i < m; i++)
            cout << *niza[i];
    }

    return 0;
}

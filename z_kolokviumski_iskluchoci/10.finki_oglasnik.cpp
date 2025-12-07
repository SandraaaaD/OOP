#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <string>
using namespace std;

class NegativnaVrednost
{
public:
    void message()
    {
        cout<<"Oglasot ima nevalidna vrednost za cenata i nema da bide evidentiran!"<<endl;
    }
};



class Oglas
{
    string naslov;
    string kategorija;
    string opis;
    float cena;
public:
    Oglas(string naslov="", string kategorija="", string opis="", float cena=0)
    {
        this->naslov=naslov;
        this->kategorija=kategorija;
        this->opis=opis;
        this->cena=cena;
    }

    bool operator > (Oglas other)
    {
        return cena>other.cena;
    }

    friend ostream & operator << (ostream & out,Oglas o)
    {
        out<<o.naslov<<endl;
        out<<o.opis<<endl;
        out<<o.cena<<" evra"<<endl;
        return out;
    }

    float getCena(){
        return cena;
    }

    string getKategorija(){
        return kategorija;
    }
};

class Oglasnik
{
    string ime;
    Oglas * oglasi;
    int br_oglasi;
public:
    Oglasnik(string ime="")
    {
        this->ime=ime;
        br_oglasi=0;
        //netreba tuka otvoranje nishto dinamichko msm proveri
    }

    Oglasnik & operator += (Oglas & og)
    {
        if(og.getCena()<0)
            throw NegativnaVrednost();

        Oglas * temp=new Oglas [br_oglasi+1];
        for(int i=0;i<br_oglasi;i++)
        {
            temp[i]=oglasi[i];
        }

        temp[br_oglasi]=og;
        br_oglasi++;

        delete [] oglasi;
        oglasi=temp;

        return *this;
    }

    friend ostream & operator << (ostream & out,Oglasnik o)
    {
        out<<o.ime<<endl;
        for(int i=0;i<o.br_oglasi;i++)
        {
            out<<o.oglasi[i];
        }
        out<<endl;
        return out;
    }

    void oglasiOdKategorija(const char *k)
    {
        for(int i=0;i<br_oglasi;i++)
        {
            if(oglasi[i].getKategorija().compare(k)==0)
                cout<<oglasi[i];
        }

    }

    void najniskaCena()
    {
        int min_i=0;
        for(int i=1;i<br_oglasi;i++)
        {
            if(oglasi[min_i]>oglasi[i])
                min_i=i;
        }
        cout<<oglasi[min_i];
    }
};

int main(){

    char naslov[50];
    char kategorija[30];
    char opis[100];
    float cena;
    char naziv[50];
    char k[30];
    int n;

    int tip;
    cin>>tip;

    if (tip==1){
        cout<<"-----Test Oglas & operator <<-----" <<endl;
        cin.get();
        cin.getline(naslov,49);
        cin.getline(kategorija,29);
        cin.getline(opis,99);
        cin>>cena;
        Oglas o(naslov, kategorija, opis, cena);
        cout<<o;
    }
    else if (tip==2){
        cout<<"-----Test Oglas & operator > -----" <<endl;
        cin.get();
        cin.getline(naslov,49);
        cin.getline(kategorija,29);
        cin.getline(opis,99);
        cin>>cena;
        Oglas o1(naslov, kategorija, opis, cena);
        cin.get();
        cin.getline(naslov,49);
        cin.getline(kategorija,29);
        cin.getline(opis,99);
        cin>>cena;
        Oglas o2(naslov, kategorija, opis, cena);
        if (o1>o2) cout<<"Prviot oglas e poskap."<<endl;
        else cout<<"Prviot oglas ne e poskap."<<endl;
    }
    else if (tip==3){
        cout<<"-----Test Oglasnik, operator +=, operator << -----" <<endl ;
        cin.get();
        cin.getline(naziv,49);
        cin>>n;
        Oglasnik ogl(naziv);
        for (int i = 0; i < n; i++){
            cin.get();
            cin.getline(naslov,49);
            cin.getline(kategorija,29);
            cin.getline(opis,99);
            cin>>cena;
            Oglas o(naslov, kategorija, opis, cena);
            ogl+=o;
        }
        cout<<ogl;
    }
    else if (tip==4){
        cout<<"-----Test oglasOdKategorija -----" <<endl ;
        cin.get();
        cin.getline(naziv,49);
        cin>>n;
        Oglasnik ogl(naziv);
        for (int i = 0; i < n; i++){
            cin.get();
            cin.getline(naslov,49);
            cin.getline(kategorija,29);
            cin.getline(opis,99);
            cin>>cena;
            Oglas o(naslov, kategorija, opis, cena);
            ogl+=o;
        }
        cin.get();
        cin.getline(k,29);
        cout<<"Oglasi od kategorijata: " <<k<<endl;
        ogl.oglasiOdKategorija(k);

    }
    else if (tip==5){
        cout<<"-----Test Exception -----" <<endl ;
        cin.get();
        cin.getline(naziv,49);
        cin>>n;
        Oglasnik ogl(naziv);
        for (int i = 0; i < n; i++){
            cin.get();
            cin.getline(naslov,49);
            cin.getline(kategorija,29);
            cin.getline(opis,99);
            cin>>cena;
            Oglas o(naslov, kategorija, opis, cena);
            try{
                ogl+=o;
            }
            catch (NegativnaVrednost & n)
            {
                n.message();
            }
        }
        cout<<ogl;

    }
    else if (tip==6){
        cout<<"-----Test najniskaCena -----" <<endl ;
        cin.get();
        cin.getline(naziv,49);
        cin>>n;
        Oglasnik ogl(naziv);
        for (int i = 0; i < n; i++){
            cin.get();
            cin.getline(naslov,49);
            cin.getline(kategorija,29);
            cin.getline(opis,99);
            cin>>cena;
            Oglas o(naslov, kategorija, opis, cena);
            try{
                ogl+=o;
            }
            catch (NegativnaVrednost & n)
            {
                n.message();
            }

        }
        cout<<"Oglas so najniska cena:"<<endl;
        ogl.najniskaCena();

    }
    else if (tip==7){
        cout<<"-----Test All -----" <<endl ;
        cin.get();
        cin.getline(naziv,49);
        cin>>n;
        Oglasnik ogl(naziv);
        for (int i = 0; i < n; i++){
            cin.get();
            cin.getline(naslov,49);
            cin.getline(kategorija,29);
            cin.getline(opis,99);
            cin>>cena;
            Oglas o(naslov, kategorija, opis, cena);
            try{
                ogl+=o;
            }
            catch (NegativnaVrednost & n)
            {
                n.message();
            }
        }
        cout<<ogl;

        cin.get();
        cin.get();
        cin.getline(k,29);
        cout<<"Oglasi od kategorijata: " <<k<<endl;
        ogl.oglasiOdKategorija(k);

        cout<<"Oglas so najniska cena:"<<endl;
        ogl.najniskaCena();

    }

    return 0;
}

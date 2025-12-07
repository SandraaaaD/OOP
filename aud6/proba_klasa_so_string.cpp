#include<iostream>
#include <iomanip>
#include <cstring>
#include <string>
#include <cmath>
using namespace std;

void promena(string &s)
{
    for(int i=0;i<s.length();i++)
    {
        if(s.compare(i,1,"s")==0)
            s.replace(i,1,"a");
    }
}

class TeniskiIgrach
{
protected:
    string ime;
    string prezime;
    bool liga;


public:
    TeniskiIgrach( string ime=" ", string prezime=" ", bool liga=0)
    {
       // promena(ime);
        this->ime= ime;
        cout<<ime<<endl;
        this->prezime=prezime;
        this->liga=liga;
    }

    TeniskiIgrach(const  TeniskiIgrach &other)
    {
        this->ime=other.ime;
        this->prezime=other.prezime;
        liga=other.liga;
    }

    void print_teniskiigrach()
    {
        //promena(ime);
        cout<<ime<<" "<<prezime<<" "<<liga<<endl;
    }

    friend ostream & operator << (ostream& out,const TeniskiIgrach t)
    {
        //string imeto=t.ime;
        //promena(imeto);
        //return out<<imeto<<" "<<t.prezime<<" "<<t.liga<<endl;
        return out<<t.ime<<" "<<t.prezime<<" "<<t.liga<<endl;
    }

};
int main()
{
    TeniskiIgrach t("s s l","Lob",true);
    t.print_teniskiigrach();
    cout<<t;
    return 0;
}

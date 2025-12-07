/*#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class TeniskiIgrach
{
protected:
    char ime[50];
    char prezime[50];
    bool liga;
public:
    TeniskiIgrach(char *ime=" ", char *prezime=" ", bool liga=0)
    {
        strcpy(this->ime,ime);
        strcpy(this->prezime,prezime);
        this->liga=liga;
    }

    TeniskiIgrach(const  TeniskiIgrach &other)
    {
        strcpy(ime,other.ime);
        strcpy(prezime,other.prezime);
        liga=other.liga;
    }

    void print_teniskiigrach()
    {
        cout<<ime<<" "<<prezime<<" "<<liga<<endl;
    }

    friend ostream & operator << (ostream& out,const TeniskiIgrach t)
    {
        return out<<t.ime<<" "<<t.prezime<<" "<<t.liga<<endl;
    }

};

class RangiranTeniskiIgrach : public TeniskiIgrach
{
private:
    int rang;
public:
    RangiranTeniskiIgrach(char *ime=" ", char *prezime=" ", bool liga=0,int rang=0) : TeniskiIgrach(ime,prezime,liga)
    {
        this->rang=rang;
    }

    RangiranTeniskiIgrach(const TeniskiIgrach & t,int rang) : TeniskiIgrach(t)
    {
        this->rang=rang;
    }

    RangiranTeniskiIgrach(const RangiranTeniskiIgrach &other) : TeniskiIgrach(other)
    {
        rang=other.rang;
    }

    void print_rangiranteniskiigrach()
    {
        cout<<"Ranked";
        TeniskiIgrach tmp(ime,prezime,rang);
        tmp.print_teniskiigrach();
        //TeniskiIgrach::print_teniskiigrach();
        cout<<"is ranked "<<rang<<endl;
    }

    friend ostream & operator << (ostream& out,const RangiranTeniskiIgrach rt)
    {
        out<<"Ranked";
        TeniskiIgrach tmp(rt);
        out<<tmp;
        out<<"is ranked "<<rt.rang<<endl;
        return out;
    }
};

int main()
{
    TeniskiIgrach t("J","L",true);
    cout<<t;
    RangiranTeniskiIgrach rt1("J","L",true,10);
    cout<<rt1;

    RangiranTeniskiIgrach rt(t,10);
    cout<<rt;
    RangiranTeniskiIgrach nov;
    nov.print_rangiranteniskiigrach();
    return 0;
}*/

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
        if(s.compare(i,1,"J")==0)
            s.replace(i,1,"a");
    }
}

class TeniskiIgrach
{
protected:
    string ime;
    string prezime;
    bool liga;

    void promena1()
    {
        for(int i=0;i<ime.length();i++)
        {
            if(ime.compare(i,1,"J")==0)
                ime.replace(i,1,"a");
        }
    }

public:
    TeniskiIgrach( string ime=" ", string prezime=" ", bool liga=0)
    {
        this->ime=ime;
        promena1();
        this->prezime=prezime;
        this->liga=liga;
    }

    TeniskiIgrach(const  TeniskiIgrach &other)
    {
        this->ime=other.ime;
        promena1();
        this->prezime=other.prezime;
        liga=other.liga;
    }

    void print_teniskiigrach()
    {
        cout<<ime<<" "<<prezime<<" "<<liga;
    }

    friend ostream & operator << (ostream& out,const TeniskiIgrach t)
    {
        return out<<t.ime<<" "<<t.prezime<<" "<<t.liga;
    }

};

class RangiranTeniskiIgrach : public TeniskiIgrach
{
private:
    int rang;
public:
    RangiranTeniskiIgrach(string ime=" ", string prezime=" ", bool liga=0,int rang=0) : TeniskiIgrach(ime,prezime,liga)
    {
        this->rang=rang;
    }

    RangiranTeniskiIgrach(const TeniskiIgrach & t,int rang) : TeniskiIgrach(t)
    {
        this->rang=rang;
    }

    RangiranTeniskiIgrach(const RangiranTeniskiIgrach &other) : TeniskiIgrach(other)
    {
        rang=other.rang;
    }

    void print_rangiranteniskiigrach()
    {
        cout<<endl;
        cout<<"Ranked ";
        /*TeniskiIgrach tmp(ime,prezime,rang);
        tmp.print_teniskiigrach();*/
        TeniskiIgrach::print_teniskiigrach();
        cout<<" is ranked "<<rang<<endl;
    }

    friend ostream & operator << (ostream& out,const RangiranTeniskiIgrach rt)
    {
        out<<endl;
        out<<"Ranked ";
        TeniskiIgrach tmp(rt);
        out<<tmp;
        out<<" is ranked "<<rt.rang<<endl;
        return out;
    }
};

int main()
{
    TeniskiIgrach t("JO","L",true);
    cout<<t;
   // RangiranTeniskiIgrach rt1("A","B", false,5);
   // rt1.print_rangiranteniskiigrach();
    RangiranTeniskiIgrach rt(t,10);
    rt.print_rangiranteniskiigrach();
    return 0;
}
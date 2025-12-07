#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Patnik
{
    char ime[100];
    int klasa;
    bool velosiped;

public:
    Patnik(char *ime=" ", int klasa=1, bool velosiped=0)
    {
        strcpy(this->ime,ime);
        this->klasa=klasa;
        this->velosiped=velosiped;
    }

    Patnik(const Patnik & other)
    {
        strcpy(this->ime,other.ime);
        this->klasa=other.klasa;
        this->velosiped=other.velosiped;
    }

    Patnik & operator = (const Patnik & other)
    {
        if(this!=&other)
        {
            strcpy(this->ime,other.ime);
            this->klasa=other.klasa;
            this->velosiped=other.velosiped;
        }
        return *this;
    }


    /*void print_patnik()
    {
        cout<<ime<<endl;
        cout<<klasa<<endl;
        cout<<velosiped<<endl;
    }*/

    friend ostream  &operator << (ostream & out,const Patnik patnik)
    {
        out << patnik.ime<< " "<<patnik.klasa<<" "<<patnik.velosiped<<endl;
        return out;
    }

    friend class Voz;
};

class Voz
{
    char destinacija[100];
    Patnik *patnici;
    int br_patnici;
    int br_dozvolemi_velosipedi;

public:
    Voz(char destinacija[]="Sk-Bt", int br_dozvolemi_velosipedi=0)
    {
        strcpy(this->destinacija,destinacija);
        br_patnici=0;
        this->br_dozvolemi_velosipedi=br_dozvolemi_velosipedi;
        patnici=new Patnik[br_patnici]; //br_dozvoleni_velosipedi
        /*for(int i=0;i< this->br_patnici;i++)
        {
            this->patnici[i]=patnici[i];
        }*/

    }

    Voz(const Voz &other)
    {
        strcpy(destinacija,other.destinacija);
        br_patnici=other.br_patnici;
        br_dozvolemi_velosipedi=other.br_dozvolemi_velosipedi;
        patnici=new Patnik[br_patnici]; // br_dozvolemi_velosipedi
        for(int i=0;i<other.br_patnici;i++)
        {
            patnici[i]=other.patnici[i];
        }
    }

    Voz &operator = (const Voz &other)
    {
        if(this!=&other)
        {
            delete [] patnici;
            strcpy(this->destinacija,destinacija);
            br_dozvolemi_velosipedi=other.br_dozvolemi_velosipedi;
            br_patnici=other.br_patnici;
            patnici=new Patnik[br_patnici]; //br_dozvolemi_velosipedi

            for(int i=0;i<other.br_patnici;i++)
            {
                patnici[i]=other.patnici[i];
            }
        }
        return *this;
    }

    Voz &operator += (Patnik patnik)
    {
        Patnik *temp=new Patnik[br_patnici+1];
        for(int i=0;i<br_patnici;i++)
        {
            temp[i]=patnici[i];
        }

        delete [] patnici;
        patnici=temp;


        patnici[br_patnici]=patnik;
        br_patnici++;

        return *this;
    }

    friend ostream  &operator << (ostream & out,const Voz voz)
    {
        out<<voz.destinacija<<" "<<voz.br_patnici<<" "<<voz.br_dozvolemi_velosipedi<<endl;
        for(int i=0;i<voz.br_patnici;i++)
        {
            out<<voz.patnici[i];
        }
        return out;
    }


    ~Voz()
    {
        delete[] patnici; // Deallocate memory
    }


    /*void patniciNemaMesto()
    {
        int klasa1_ostanati=0;
        int klasa2_ostanati=0;
        int vlezeni_so_velosped=0;
        for(int i=0;i<br_patnici;i++)
        {
            if(patnici[i].klasa==1)
            {
                if(patnici[i].velosiped==0)
                {
                    this[br_patnici]+=patnici[i];
                }

                else if(vlezeni_so_velosped<br_dozvolemi_velosipedi)
                {
                    *this+=patnici[i];
                    vlezeni_so_velosped++;
                }
                else
                    klasa1_ostanati++;
            }
        }

        for(int i=0;i<br_patnici;i++)
        {
            if(patnici[i].klasa==2)
            {
                if(patnici[i].velosiped==0)
                    *this+=patnici[i];
                else if(vlezeni_so_velosped<br_dozvolemi_velosipedi)
                {
                    *this+=patnici[i];
                    vlezeni_so_velosped++;
                }
                else
                    klasa2_ostanati++;
            }
        }
        cout<<"Brojot na patnici od 1-va klasa koi ostanale bez mesto e: "<<klasa1_ostanati<<endl;
        cout<<"Brojot na patnici od 2-ra klasa koi ostanale bez mesto e: "<<klasa2_ostanati<<endl;
    }*/

    void patniciNemaMesto()
    {
        int klasa1_ostanati=0;
        int klasa2_ostanati=0;
        int vlezeni_so_velosped=0;
        for(int i=0;i<br_patnici;i++)
        {
            if(patnici[i].klasa==1  && patnici[i].velosiped==1)
            {
                if(vlezeni_so_velosped<br_dozvolemi_velosipedi)
                {
                    vlezeni_so_velosped++;
                }
                else
                    klasa1_ostanati++;
            }
        }

        for(int i=0;i<br_patnici;i++)
        {
            if(patnici[i].klasa==2 && patnici[i].velosiped==1)
            {
                if(vlezeni_so_velosped<br_dozvolemi_velosipedi)
                {
                    vlezeni_so_velosped++;
                }
                else
                    klasa2_ostanati++;
            }
        }
        cout<<"Brojot na patnici od 1-va klasa koi ostanale bez mesto e: "<<klasa1_ostanati<<endl;
        cout<<"Brojot na patnici od 2-ra klasa koi ostanale bez mesto e: "<<klasa2_ostanati<<endl;
    }
};

int main()
{
    /*Patnik p1("Simona",1,0);
    Patnik p2("Sara",2,1);
    Patnik p3("Sanja",1,1);
    cout<<p1;
    Voz v;
    cout<<v;
    v+=p1;
    v+=p2;
    v+=p3;
    cout<<v;
    return 0;*/

    Patnik p;
    char ime[100], destinacija[100];
    int n;
    bool velosiped;
    int klasa;
    int maxv;
    cin >> destinacija >> maxv;
    cin >> n;
    Voz v(destinacija, maxv);
    //cout<<v<<endl;
    for (int i = 0; i < n; i++){
        cin >> ime >> klasa >> velosiped;
        Patnik p(ime, klasa, velosiped);
        //cout<<p<<endl;
        v += p;
    }
    cout << v;
    v.patniciNemaMesto();

    return 0;
}



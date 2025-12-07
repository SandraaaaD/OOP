#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Museum
{
protected:
    string ime;
    string grad;
    double osnovna_cena;
    int br_rab_chas;
public:
    Museum(string ime="", string grad="", double osnovna_cena=0.0, int br_rab_chas=0)
    {
        this->ime=ime;
        this->grad=grad;
        this->osnovna_cena=osnovna_cena;
        this->br_rab_chas=br_rab_chas;
    }

    /*Vozac(const Vozac &other)
    {
        strcpy(this->ime,other.ime);
        this->vozrast=other.vozrast;
        this->br_trki=other.br_trki;
        this->veteran=other.veteran;
    }*/

    virtual void printDetails()=0;
    virtual double calculateTicketCost()=0;

    int getBrRabChas() const {
        return br_rab_chas;
    }


};

class ScientificMuseum :public Museum
{
protected:
    bool postavki;
    int prez;
public:
    ScientificMuseum(string ime="", string grad="", double osnovna_cena=0.0, int br_rab_chas=0, bool postavki=0, int prez=0) : Museum(ime,grad,osnovna_cena,br_rab_chas)
    {
        this->postavki=postavki;
        this->prez=prez;
    }

    double calculateTicketCost() override
    {
        double cena=osnovna_cena;
        if(postavki==1)
            cena*=1.12;
        cena+=6*prez;

        return cena;
    }


    void printDetails() override
    {
        cout<<ime<<" - (Scientific) "<<grad<<" "<<prez<<" "<<calculateTicketCost()<<endl;
    }


};


class ArtMuseum :public Museum
{
protected:
    bool amizlozhbi;
    int br_orginalni_dela;
public:
    ArtMuseum(string ime="", string grad="", double osnovna_cena=0.0, int br_rab_chas=0, bool amizlozhbi=1, int br_orginalni_dela=0) : Museum(ime,grad,osnovna_cena,br_rab_chas)
    {
        this->amizlozhbi=amizlozhbi;
        this->br_orginalni_dela=br_orginalni_dela;
    }

    double calculateTicketCost() override
    {
        double cena=osnovna_cena;
        if(amizlozhbi==1)
            cena*=0.82;
        cena+=3*br_orginalni_dela;

        return cena;
    }


    void printDetails() override
    {
        cout<<ime<<" - (Art) "<<grad<<" "<<amizlozhbi<<" "<<calculateTicketCost()<<endl;
    }
};


int findCheapestScientificMuseum(Museum **m, int n)
{
    int indeks_tochen=-1;
    double najniska_cena=100000;
    for(int i=0;i<n;i++)
    {
        ScientificMuseum * casted_scm=dynamic_cast<ScientificMuseum *>(m[i]);
        if(casted_scm)
        {
            if(indeks_tochen==-1)
            {
                indeks_tochen=1;
            }
            else
            {
                if(m[i]->calculateTicketCost()<m[indeks_tochen]->calculateTicketCost())
                {
                    indeks_tochen=i;
                }

                else if(m[i]->calculateTicketCost()==m[indeks_tochen]->calculateTicketCost())
                {
                    if(m[i]->getBrRabChas()<=m[i]->getBrRabChas())
                        indeks_tochen=i;
                }
            }
        }
    }

    return indeks_tochen;

}

int main()
{
    int n, testCase, type;
    cin >> testCase >> n;
    cin.ignore();

    Museum** m = new Museum*[n];

    for (int i = 0; i < n; ++i) {
        string name;
        string city;
        float base_price;
        int working_hours;

        cin >> type;
        cin.ignore();
        getline(cin, name);
        getline(cin, city);
        cin >> base_price;
        cin.ignore();
        cin >> working_hours;
        cin.ignore();

        if (type == 1) {
            bool interactive_shows;
            int multimedia_pres;

            cin >> interactive_shows >> multimedia_pres;
            cin.ignore();

            m[i] = new ScientificMuseum(name, city, base_price, working_hours, interactive_shows, multimedia_pres);
        } else {
            bool amateur_shows;
            int original_artwork;

            cin >> amateur_shows >> original_artwork;
            cin.ignore();

            m[i] = new ArtMuseum(name, city, base_price, working_hours, amateur_shows, original_artwork);
        }
    }

    if(testCase == 1){
        cout << "Abstract and child classes OK" << endl;
    }
    else if(testCase == 2){
        for(int i = 0; i < n; i++){
            cout << m[i]->calculateTicketCost() << endl;
        }
        cout << "calculateTicketCost method OK" << endl;
    }
    else if(testCase == 3){
        for(int i = 0; i < n; i++){
            m[i]->printDetails();
        }
        cout << "printDetail method OK" << endl;
    }
    else if(testCase == 4){
        int cheapest_sci_museum_index = findCheapestScientificMuseum(m, n);
        if(cheapest_sci_museum_index>=0){
            m[cheapest_sci_museum_index]->printDetails();
        }else{
            cout << "Scientific Museum not found in the array!"<<endl;
        }
        cout << "findCheapestOnlineOrder method OK" << endl;
    }


    for (int i = 0; i < n; ++i) {
        delete m[i];
    }

    delete[] m;

    return 0;
}
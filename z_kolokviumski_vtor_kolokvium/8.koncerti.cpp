#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Koncert
{
protected:
    char ime[100];
    char lokacija[100];
    static double popust;
    float cena_bilet;
public:
    Koncert(char *ime="", char *lokacija="", float cena_bilet=0)
    {
        strcpy(this->ime,ime);
        strcpy(this->lokacija,lokacija);
        this->popust=popust;
        this->cena_bilet=cena_bilet;
    }

    static void setSezonskiPopust(double p)
    {
        popust=p;
    }

    virtual double cena()
    {
        return cena_bilet*(1-popust);
    }

    char *getNaziv()
    {
        return ime;
    }

    static double getSezonskiPopust()
    {
        return popust;
    }


};

double Koncert::popust=0.2;



class ElektronskiKoncert :public Koncert
{
    char *ime_dj;
    double vremetraenje_h;
    bool dnevna_nokna;
    static double popust;
public:
    ElektronskiKoncert(char *ime="", char *lokacija="", float cena_bilet=0, char *ime_dj="", double vremetraenje_h=0,bool dnevna_nokna=0) : Koncert(ime, lokacija, cena_bilet)
    {
        this->ime_dj=new char[strlen(ime_dj)+1];
        strcpy(this->ime_dj,ime_dj);
        this->vremetraenje_h=vremetraenje_h;
        this->dnevna_nokna=dnevna_nokna;
    }

    virtual double cena()
    {
        double c=Koncert::cena(); //zapishi
        if(vremetraenje_h>5)
            c+=150;
        else if(vremetraenje_h>=7)
            c+=360;

        if(dnevna_nokna)
            c-=50;
        else
            c+=100;

        return c;
    }

};

double ElektronskiKoncert::popust=0.2;


void najskapKoncert(Koncert ** koncerti, int n)
{
    int max_i=0;
    for(int i=1;i<n;i++)
    {
        if(koncerti[i]->cena()>koncerti[max_i]->cena())
            max_i=i;
    }
    cout<<"Najskap koncert: "<<koncerti[max_i]->getNaziv()<<" "<<koncerti[max_i]->cena()<<endl;

    int brojac_el=0;
    for(int i=1;i<n;i++)
    {
        ElektronskiKoncert * casted_e=dynamic_cast<ElektronskiKoncert *>(koncerti[i]);
        if(casted_e)
            brojac_el++;
    }
    cout<<"Elektronski koncerti: "<<brojac_el<<" od vkupno "<<n<<endl;

}


bool prebarajKoncert(Koncert ** koncerti, int n, char * naziv, bool elektronski)
{
    bool najdeno= false;
    if(elektronski)
    {
        for(int i=0;i<n;i++)
        {
            ElektronskiKoncert * casted_el=dynamic_cast<ElektronskiKoncert *>(koncerti[i]);
            if(casted_el && strcmp(koncerti[i]->getNaziv(),naziv)==0)
            {
                cout<<koncerti[i]->getNaziv()<<" "<<koncerti[i]->cena()<<endl;
                najdeno=true;
            }
        }

    }
    else
    {
        for(int i=0;i<n;i++)
        {
            if(strcmp(koncerti[i]->getNaziv(),naziv)==0)
            {
                cout<<koncerti[i]->getNaziv()<<" "<<koncerti[i]->cena()<<endl;
                najdeno=true;
            }
        }
    }
    return najdeno;
}
int main() {

    int tip, n, novaCena;
    char naziv[100], lokacija[100], imeDJ[40];
    bool dnevna;
    float cenaBilet, novPopust;
    float casovi;

    cin >> tip;
    if (tip == 1) {//Koncert
        cin >> naziv >> lokacija >> cenaBilet;
        Koncert k1(naziv, lokacija, cenaBilet);
        cout << "Kreiran e koncert so naziv: " << k1.getNaziv() << endl;
    } else if (tip == 2) {//cena - Koncert
        cin >> naziv >> lokacija >> cenaBilet;
        Koncert k1(naziv, lokacija, cenaBilet);
        cout << "Osnovna cena na koncertot so naziv " << k1.getNaziv() << " e: " << k1.cena() << endl;
    } else if (tip == 3) {//ElektronskiKoncert
        cin >> naziv >> lokacija >> cenaBilet >> imeDJ >> casovi >> dnevna;
        ElektronskiKoncert s(naziv, lokacija, cenaBilet, imeDJ, casovi, dnevna);
        cout << "Kreiran e elektronski koncert so naziv " << s.getNaziv() << " i sezonskiPopust "
             << s.getSezonskiPopust() << endl;
    } else if (tip == 4) {//cena - ElektronskiKoncert
        cin >> naziv >> lokacija >> cenaBilet >> imeDJ >> casovi >> dnevna;
        ElektronskiKoncert s(naziv, lokacija, cenaBilet, imeDJ, casovi, dnevna);
        cout << "Cenata na elektronskiot koncert so naziv " << s.getNaziv() << " e: " << s.cena() << endl;
    }

    else if (tip==5) {//najskapKoncert

    }
    else if (tip==6) {//prebarajKoncert
        Koncert ** koncerti = new Koncert *[5];
        int n;
        koncerti[0] = new Koncert("Area","BorisTrajkovski",350);
        koncerti[1] = new ElektronskiKoncert("TomorrowLand","Belgium",8000,"Afrojack",7.5,false);
        koncerti[2] = new ElektronskiKoncert("SeaDance","Budva",9100,"Tiesto",5,true);
        koncerti[3] = new Koncert("Superhiks","PlatoUkim",100);
        koncerti[4] = new ElektronskiKoncert("CavoParadiso","Mykonos",8800,"Guetta",3,true);
        char naziv[100];
        najskapKoncert(koncerti,5);
    }
    else if (tip==7){//prebaraj
        Koncert ** koncerti = new Koncert *[5];
        int n;
        koncerti[0] = new Koncert("Area","BorisTrajkovski",350);
        koncerti[1] = new ElektronskiKoncert("TomorrowLand","Belgium",8000,"Afrojack",7.5,false);
        koncerti[2] = new ElektronskiKoncert("SeaDance","Budva",9100,"Tiesto",5,true);
        koncerti[3] = new Koncert("Superhiks","PlatoUkim",100);
        koncerti[4] = new ElektronskiKoncert("CavoParadiso","Mykonos",8800,"Guetta",3,true);
        char naziv[100];
        bool elektronski;
        cin>>elektronski;
        if(prebarajKoncert(koncerti,5, "Area",elektronski))
            cout<<"Pronajden"<<endl;
        else cout<<"Ne e pronajden"<<endl;

        if(prebarajKoncert(koncerti,5, "Area",!elektronski))
            cout<<"Pronajden"<<endl;
        else cout<<"Ne e pronajden"<<endl;

    }
    else if (tip==8){//smeni cena
        Koncert ** koncerti = new Koncert *[5];
        int n;
        koncerti[0] = new Koncert("Area","BorisTrajkovski",350);
        koncerti[1] = new ElektronskiKoncert("TomorrowLand","Belgium",8000,"Afrojack",7.5,false);
        koncerti[2] = new ElektronskiKoncert("SeaDance","Budva",9100,"Tiesto",5,true);
        koncerti[3] = new Koncert("Superhiks","PlatoUkim",100);
        koncerti[2] -> setSezonskiPopust(0.9);
        najskapKoncert(koncerti,4);
    }


}
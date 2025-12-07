#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Pacient
{
    char ime_i_prezime[100];
    bool zdravstveno;
    int br_pregledi;
public:
    Pacient(char *ime_i_prezime=" ", bool zdravstveno=0, int br_pregledi=1)
    {
        strcpy(this->ime_i_prezime,ime_i_prezime);
        this->zdravstveno=zdravstveno;
        this->br_pregledi=br_pregledi;
    }

    Pacient(const Pacient & other)
    {
        strcpy(ime_i_prezime,other.ime_i_prezime);
        zdravstveno=other.zdravstveno;
        br_pregledi=other.br_pregledi;
    }

    void print()
    {
        cout<<ime_i_prezime<<" "<<zdravstveno<<" "<<br_pregledi<<endl;
    }

    bool isZdravstveno() const {
        return zdravstveno;
    }

    int getBrPregledi() const {
        return br_pregledi;
    }

    friend int main();
};

class MaticenDoktor
{
    char ime[100];
    int br_pacienti;
    Pacient pacieni[100];
    float cena_pregled;

public:
    MaticenDoktor()
    {
        strcpy(ime," ");
        br_pacienti=0;
        cena_pregled=0.0;
    }

    MaticenDoktor(char *ime, int br_pacienti, Pacient *pacieni, float cena_pregled)
    {
        strcpy(this->ime,ime);
        this->br_pacienti=br_pacienti;
        this->cena_pregled=cena_pregled;
        for(int i=0;i<this->br_pacienti;i++)
            this->pacieni[i]=pacieni[i];
    }

    friend void najuspesen_doktor(MaticenDoktor doktori[],int n);
    friend int main();
};

void najuspesen_doktor(MaticenDoktor doktori[],int n)
{
    float max_suma=0;
    MaticenDoktor max_doktor;
    for(int i=0;i<n;i++)
    {
        float suma=0;
        for(int j=0;j<doktori[i].br_pacienti;j++)
        {
            if(doktori[i].pacieni[j].isZdravstveno()==0)
                suma+=(doktori[i].cena_pregled*doktori[i].pacieni[j].getBrPregledi());
        }

        if(suma>max_suma)
        {
            max_suma=suma;
            max_doktor=doktori[i];
        }

        else if(suma==max_suma)
        {
            int br_pregledi_i=0;
            int br_pregledi_max=0;

            for(int j=0;j<doktori[i].br_pacienti;j++)
            {
                br_pregledi_i+=doktori[i].pacieni[j].getBrPregledi();
            }

            for(int j=0;j<max_doktor.br_pacienti;j++)
            {
                br_pregledi_max+=max_doktor.pacieni[j].getBrPregledi();
            }

            if(br_pregledi_i>br_pregledi_max)
            {
                max_suma=suma;
                max_doktor=doktori[i];
            }
        }
    }
    int br_pregledi_max=0;

    for(int j=0;j<max_doktor.br_pacienti;j++)
    {
        br_pregledi_max+=max_doktor.pacieni[j].getBrPregledi();
    }

    cout<<max_doktor.ime<<" "<<std::fixed<< setprecision(2)<<max_suma<<" "<<br_pregledi_max<<endl;
}

int main()
{
    int i, j, n, broj;
    MaticenDoktor md[200];
    scanf("%d", &n);
    for (i = 0; i < n; i++){
        //ime na doktor
        scanf("%s", &md[i].ime);
        //broj na pacienti
        scanf("%d", &md[i].br_pacienti);
        //cena na pregled
        scanf("%f", &md[i].cena_pregled);

        for (j = 0; j < md[i].br_pacienti; j++){
            scanf("%s", &md[i].pacieni[j].ime_i_prezime);
            scanf("%d", &md[i].pacieni[j].zdravstveno);
            scanf("%d", &md[i].pacieni[j].br_pregledi);
        }
    }
    najuspesen_doktor(md, n);

    return 0;
}



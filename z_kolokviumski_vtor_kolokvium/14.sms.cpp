#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class SMS
{
protected:
    double osnovna_cena;
    char broj_na_primach[12];

public:
    SMS(char *broj_na_primach="",double osnovna_cena=0)
    {
        this->osnovna_cena=osnovna_cena;
        strcpy(this->broj_na_primach,broj_na_primach);
    }

    virtual double SMS_cena()=0;

    friend ostream & operator << (ostream & out,SMS & s)
    {
        return out<<"Tel: "<<s.broj_na_primach<<" - cena: "<<s.SMS_cena()<<"den."<<endl;
    }


};



class RegularSMS :public SMS
{
    char tekst[500];
    bool roaming;
    static double procent;
public:
    RegularSMS(char *broj_na_primach="",double osnovna_cena=0,char *tekst="", bool roaming=0) : SMS(broj_na_primach,osnovna_cena)
    {
        strcpy(this->tekst,tekst);
        this->roaming=roaming;
    }

    virtual double SMS_cena()
    {
        double x;
        x=double(strlen(tekst))/160;

        int sporedba_x=x;            //mozhi i bez ovie ako sme sigurni deka nikogash nema da ima tochno 160
        if(sporedba_x!=x)            //ke bidi samo x+1 sekogash
            sporedba_x+=1;

        if(roaming)
            return (osnovna_cena*sporedba_x) + (osnovna_cena*sporedba_x*(procent/100));
        else
            return osnovna_cena*sporedba_x*1.18;
    }

    static void set_rProcent(int p)
    {
        procent=p;
    }
};

double RegularSMS::procent=300;

class SpecialSMS :public SMS
{
    bool humantarni;
    static double procent;
public:
    SpecialSMS(char *broj_na_primach="",double osnovna_cena=0, bool humantarni=0) : SMS(broj_na_primach,osnovna_cena)
    {
        this->humantarni=humantarni;
    }



    virtual double SMS_cena()
    {
        if(humantarni)
            return osnovna_cena;
        else
            return osnovna_cena+osnovna_cena*(procent/100); //vidi logika
    }

    static void set_sProcent(int p)
    {
        procent=p;
    }


};

double SpecialSMS::procent=150;

void vkupno_SMS(SMS** poraka, int n)
{
    int brojac_regular=0,brojac_special=0;
    double suma_regular=0,suma_special=0;
    for(int i=0;i<n;i++)
    {
        RegularSMS * casted_regular=dynamic_cast<RegularSMS *>(poraka[i]);
        if(casted_regular)
        {
            brojac_regular++;
            suma_regular+=poraka[i]->SMS_cena();
        }
        else
        {
            brojac_special++;
            suma_special+=poraka[i]->SMS_cena();
        }
    }

    cout<<"Vkupno ima "<<brojac_regular<<" regularni SMS poraki i nivnata cena e: "<<suma_regular<<endl;
    cout<<"Vkupno ima "<<brojac_special<<" specijalni SMS poraki i nivnata cena e: "<<suma_special<<endl;
}


int main(){

    char tel[20], msg[1000];
    float cena;
    float price;
    int p;
    bool roam, hum;
    SMS  **sms;
    int n;
    int tip;

    int testCase;
    cin >> testCase;

    if (testCase == 1){
        cout << "====== Testing RegularSMS class ======" << endl;
        cin >> n;
        sms = new SMS *[n];

        for (int i = 0; i < n; i++){
            cin >> tel;
            cin >> cena;
            cin.get();
            cin.getline(msg, 1000);
            cin >> roam;
            cout << "CONSTRUCTOR" << endl;
            sms[i] = new RegularSMS(tel, cena, msg, roam);
            cout << "OPERATOR <<" << endl;
            cout << *sms[i];
        }
        for (int i = 0; i<n; i++) delete sms[i];
        delete[] sms;
    }
    if (testCase == 2){
        cout << "====== Testing SpecialSMS class ======" << endl;
        cin >> n;
        sms = new SMS *[n];

        for (int i = 0; i < n; i++){
            cin >> tel;
            cin >> cena;
            cin >> hum;
            cout << "CONSTRUCTOR" << endl;
            sms[i] = new SpecialSMS(tel, cena, hum);
            cout << "OPERATOR <<" << endl;
            cout << *sms[i];
        }
        for (int i = 0; i<n; i++) delete sms[i];
        delete[] sms;
    }

    if (testCase == 3){
        cout << "====== Testing method vkupno_SMS() ======" << endl;
        cin >> n;
        sms = new SMS *[n];

        for (int i = 0; i<n; i++){

            cin >> tip;
            cin >> tel;
            cin >> cena;
            if (tip == 1) {

                cin.get();
                cin.getline(msg, 1000);
                cin >> roam;

                sms[i] = new RegularSMS(tel, cena, msg, roam);

            }
            else {
                cin >> hum;

                sms[i] = new SpecialSMS(tel, cena, hum);
            }
        }

        vkupno_SMS(sms, n);
        for (int i = 0; i<n; i++) delete sms[i];
        delete[] sms;
    }

    if (testCase == 4){
        cout << "====== Testing RegularSMS class with a changed percentage======" << endl;
        SMS *sms1, *sms2;
        cin >> tel;
        cin >> cena;
        cin.get();
        cin.getline(msg, 1000);
        cin >> roam;
        sms1 = new RegularSMS(tel, cena, msg, roam);
        cout << *sms1;

        cin >> tel;
        cin >> cena;
        cin.get();
        cin.getline(msg, 1000);
        cin >> roam;
        cin >> p;
        RegularSMS::set_rProcent(p);
        sms2 = new RegularSMS(tel, cena, msg, roam);
        cout << *sms2;

        delete sms1, sms2;
    }
    if (testCase == 5){
        cout << "====== Testing SpecialSMS class with a changed percentage======" << endl;
        SMS *sms1, *sms2;
        cin >> tel;
        cin >> cena;
        cin >> hum;
        sms1 = new SpecialSMS(tel, cena, hum);
        cout << *sms1;

        cin >> tel;
        cin >> cena;
        cin >> hum;
        cin >> p;
        SpecialSMS::set_sProcent(p);
        sms2 = new SpecialSMS(tel, cena, hum);
        cout << *sms2;

        delete sms1, sms2;
    }



    return 0;
}
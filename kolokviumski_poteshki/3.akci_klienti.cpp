#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class StockRecord
{
    char ID[13];
    char ime[50];
    float kupovna_cena;
    float momentalna_cena;
    int br_akcii;
public:
    StockRecord(char *ID="123", char *ime="Sos", float kupovna_cena=5000, float momentalna_cena=6000, int br_akcii=0)
    {
        strcpy(this->ID,ID);
        strcpy(this->ime,ime);
        this->kupovna_cena=kupovna_cena;
        this->momentalna_cena=momentalna_cena;
        this->br_akcii=br_akcii;
    }

    StockRecord(const StockRecord &other)
    {
        strcpy(ID,other.ID);
        strcpy(ime,other.ime);
        kupovna_cena=other.kupovna_cena;
        momentalna_cena=other.momentalna_cena;
        br_akcii=other.br_akcii;
    }

    StockRecord & operator = (const StockRecord &other)
    {
        if(this!=&other)
        {
            strcpy(ID,other.ID);
            strcpy(ime,other.ime);
            kupovna_cena=other.kupovna_cena;
            momentalna_cena=other.momentalna_cena;
            br_akcii=other.br_akcii;
        }
        return *this;
    }

    void setNewPrice(double c)
    {
        momentalna_cena=c;
    }

    double value()
    {
        return br_akcii*momentalna_cena;
    }

    double profit() const
    {
        return br_akcii*(momentalna_cena-kupovna_cena);
    }

    friend ostream & operator << (ostream & out,const StockRecord stockRecord)
    {
        out<<stockRecord.ime<<" "<<stockRecord.br_akcii<<" "<<stockRecord.kupovna_cena<<" "<<stockRecord.momentalna_cena<<" ";
        out<<stockRecord.profit()<< endl;
        return out;
    }

    friend class Client;
};

class Client
{
    char ime_i_prezime[60];
    int id;
    StockRecord *kompanii;
    int br_kompanii;
public:
    Client(char ime_i_prezime[]="Sandra Damcheva",int id=0)
    {
        strcpy(this->ime_i_prezime,ime_i_prezime);
        this->id=id;
        br_kompanii=0;
        this->kompanii=new StockRecord[br_kompanii];
    }

    Client(const Client & other)
    {
        strcpy(ime_i_prezime,other.ime_i_prezime);
        id=other.id;
        br_kompanii=other.br_kompanii;
        kompanii=new StockRecord[other.br_kompanii];
        for(int i=0;i<br_kompanii;i++)
        {
            kompanii[i]=other.kompanii[i];
        }
    }

    Client & operator =(const Client & other)
    {
        if(this!=&other)
        {
            strcpy(ime_i_prezime,other.ime_i_prezime);
            id=other.id;
            br_kompanii=other.br_kompanii;
            kompanii=new StockRecord[other.br_kompanii];
            for(int i=0;i<br_kompanii;i++) //dali other.?
            {
                kompanii[i]=other.kompanii[i];
            }
        }
        return *this;
    }

    double totalValue() const
    {
        int suma=0;
        for(int i=0;i<br_kompanii;i++)
        {
            suma+=kompanii[i].value();
        }
        return suma;
    }

    Client & operator += (StockRecord & stockRecord)
    {
        StockRecord *temp=new StockRecord[br_kompanii+1];
        for(int i=0;i<br_kompanii;i++)
        {
            temp[i]=kompanii[i];
        }
        delete [] kompanii;
        kompanii=temp;

        kompanii[br_kompanii]=stockRecord;
        br_kompanii++;

        return *this;
    }

    friend ostream & operator << (ostream & out,const Client client)
    {
        out<<client.id<<" ";
        out<<client.totalValue()<<endl;
        for(int i=0;i<client.br_kompanii;i++)
        {
            out<<client.kompanii[i];
        }
        return out;
    }
};

/*int main()
{
    StockRecord s1("58965","Simona",6000,8000,3);
    StockRecord s2("56252","Sara",9000,5000,6);
    //cout<<s1<<s2;

    Client c;
    cout<<c;
    c+=s1;
    cout<<c;
    return 0;
}*/

int main(){

    int test;
    cin >> test;

    if(test == 1){
        double price;
        cout << "=====TEST NA KLASATA StockRecord=====" << endl;
        StockRecord sr("1", "Microsoft", 60.0, 100);
        cout << "Konstruktor OK" << endl;
        cin >> price;
        sr.setNewPrice(price);
        cout << "SET metoda OK" << endl;
    }
    else if(test == 2){
        cout << "=====TEST NA METODITE I OPERATOR << OD KLASATA StockRecord=====" << endl;
        char id[12], company[50];
        double price, newPrice;
        int n, shares;
        cin >> n;
        for(int i = 0; i < n; ++i){
            cin >> id;
            cin >> company;
            cin >> price;
            cin >> newPrice;
            cin >> shares;
            StockRecord sr(id, company, price, shares);
            sr.setNewPrice(newPrice);
            cout << sr.value() << endl;
            cout << sr;
        }
    }
    else if(test == 3){
        cout << "=====TEST NA KLASATA Client=====" << endl;
        char companyID[12], companyName[50], clientName[50];
        int clientID, n, shares;
        double oldPrice, newPrice;
        bool flag = true;
        cin >> clientName;
        cin >> clientID;
        cin >> n;
        Client c(clientName, clientID);
        cout << "Konstruktor OK" << endl;
        for(int i = 0; i < n; ++i){
            cin >> companyID;
            cin >> companyName;
            cin >> oldPrice;
            cin >> newPrice;
            cin >> shares;
            StockRecord sr(companyID, companyName, oldPrice, shares);
            sr.setNewPrice(newPrice);
            c += sr;
            if(flag){
                cout << "Operator += OK" << endl;
                flag = false;
            }
        }
        cout << c;
        cout << "Operator << OK" << endl;
    }
    return 0;

}

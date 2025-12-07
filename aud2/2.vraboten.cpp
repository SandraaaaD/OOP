#include <iostream>
#include <cstring>
using namespace std;


enum Tip_na_vraboten
{
    vraboten,
    shef,
    sopstvenik
};


class Vraboten
{
private:
    char ime[50];
    int plata;
    Tip_na_vraboten rabotna_pozcija;
public:
    Vraboten(char _ime[]="Sandra",int _plata=20000, Tip_na_vraboten _rabotna_pozicija=Tip_na_vraboten(0)) //_rabotna_pozicija=vraboten isto e
    {
        strcpy(ime,_ime);
        plata=_plata;
        //rabotna_pozcija=vraboten;
        //rabotna_pozcija=Tip_na_vraboten(0);
        rabotna_pozcija=_rabotna_pozicija;
    }

    void setIme(char _ime[])
    {
        strcpy(ime,_ime);
    }

    void setPlata(int _plata)
    {
        plata=_plata;
    }

    void setPozicija(Tip_na_vraboten _rabotna_pozicija)
    {
        rabotna_pozcija=_rabotna_pozicija;
    }

  //  ~Vraboten();
  int getPlata()
  {
      return plata;
  }





    void print()
    {
        //cout<<ime<<" "<<plata<<" "<<rabotna_pozcija<<endl;
        cout<<ime<<" "<<plata<<" ";
        switch (rabotna_pozcija)
        {
            case vraboten:
            {
                cout<<"vraboten"<<endl;
                break;
            }
            case shef:
            {
                cout<<"shef"<<endl;
                break;
            }
            case sopstvenik:
            {
                cout<<"sopstvenik"<<endl;
                break;
            }
        }
    }

};

/*void sort(Vraboten vraboten[],int n)
{
    for(int i=0;i<n-1;i++)
    {
        if(vraboten[i].getPlata()>vraboten[i+1].getPlata())
            swap(vraboten[i],vraboten[i+1]);
    }
}*/

void sort(Vraboten vraboten[],int n)
{
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-1-i;j++)
        {
            if(vraboten[j].getPlata()>vraboten[j+1].getPlata())
                swap(vraboten[j],vraboten[j+1]);
        }

    }
}

int main()
{
    int n;
    cin>>n;
    Vraboten vraboten[50];
    char ime[10];
    int plata;
    int rabotna_pozcija;
    for(int i=0;i<n;i++)
    {
        cin>>ime>>plata>>rabotna_pozcija;
        vraboten[i]=Vraboten(ime,plata,Tip_na_vraboten(rabotna_pozcija)); //vidi vtet poslednoto //tuka go vikssh faktichki konstruktoro

        /*vraboten[i].setIme(ime);
        vraboten[i].setPlata(plata);
        vraboten[i].setPozicija(Tip_na_vraboten(rabotna_pozcija));*/
    }

    sort(vraboten,n);

    for(int i=0;i<n;i++)
    {
        vraboten[i].print();
    }
    return 0;
}
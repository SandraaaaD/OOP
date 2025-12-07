#include <iostream>
#include <cmath>
#include <cstring>
using namespace std;

struct Item
{
    char ime[10];
    int cena;
};

struct Shoppingcard
{
    int id;
    int br_proizvodi;
    Item proizvod[100];
};

void read_Item(Item * proizvod)
{
    cin>>proizvod->ime>>proizvod->cena;
}

void read_Shoppingcard(Shoppingcard * koshnichka)
{
    cin>>koshnichka->id>>koshnichka->br_proizvodi;
    for(int i=0;i<koshnichka->br_proizvodi;i++)
        read_Item(&koshnichka->proizvod[i]);
}

void printAveragePriceOfLowestItems(Shoppingcard koshnichka[],int n)
{
    int min;
    int suma=0;
    int br_produkti=0;
    for(int i=0;i<n;i++)
    {
        min=10000;
        for(int j=0;j<koshnichka[i].br_proizvodi;j++)
        {
            if(koshnichka[i].proizvod[j].cena<min)
            {
                min=koshnichka[i].proizvod[j].cena;
            }
        }
        suma+=min;
        //br_produkti += koshnichka[i].br_proizvodi;
    }
    float prosek;
    prosek=static_cast<float>(suma) / n;
    cout<<"Average: "<<prosek<<endl;
}

void printHighestPricedItem(Shoppingcard koshnichka[],int n)
{
    int max_cena=0;
    char max_proizvod_ime[10];
    int max_koshnichka_id;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<koshnichka->br_proizvodi;j++)
        {
            if(koshnichka[i].proizvod[j].cena>max_cena)
            {
                max_cena=koshnichka[i].proizvod[j].cena;
                strcpy(max_proizvod_ime,koshnichka[i].proizvod[j].ime);
                max_koshnichka_id=koshnichka[i].id;
            }
        }
    }
    cout<<"Shopping cart id: "<<max_koshnichka_id<<endl;
    cout<<"Product: "<<max_proizvod_ime<<endl;
}

int main()
{
    int n;
    cin>>n;
    Shoppingcard koshnichka[100];
    for(int i=0;i<n;i++)
        read_Shoppingcard(&koshnichka[i]);

    printAveragePriceOfLowestItems(koshnichka,n);
    printHighestPricedItem(koshnichka,n);
    return 0;
}
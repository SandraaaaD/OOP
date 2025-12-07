#include <iostream>
#include <cstring>
using namespace std;

struct Call
{
    int day;
    int month;
    int year;
    char broj_shto_bara[10];
    char baran_broj[10];
    int vremetraenje;

    /*void read()
    {
        cin>>day>>month>>year>>vremetraenje>>broj_shto_bara>>baran_broj;
    }

    void print()
    {
        cout<<day<<"."<<month<<"."<<year;
    }*/
};

void read(Call * c)
{
    cin>>c->day>>c->month>>c->year>>c->broj_shto_bara>>c->baran_broj>>c->vremetraenje;
}

void print(Call c)
{
    cout<<c.day<<"/"<<c.month<<"/"<<c.year<<endl;
    cout<<c.broj_shto_bara<<" "<<c.baran_broj<<endl;
    cout<<c.vremetraenje<<endl;
}

void sortiranje(Call c[],int n)
{
    for(int i=0;i<n;i++)
    {
        if(strcmp(c[i].broj_shto_bara,"070214001")==0)
        {
            if(c[i].year==2019 || c[i].year==2020)
            {
                print(c[i]);
            }
        }
    }

}

int vkupno_vremetraenje(Call c[],int n)
{
    int vkupno=0;
    for(int i=0;i<n;i++)
    {
        if(strcmp(c[i].broj_shto_bara,"070214001")==0)
        {
            if(c[i].year==2019 || c[i].year==2020)
            {
                vkupno+=c[i].vremetraenje;
            }
        }
    }
    return vkupno;
}
int main()
{
    int n;
    cin>>n;
    Call c[100];
    for(int i=0;i<n;i++)
    {
        read(&c[i]); //mozhi i sortiranje direk tuka bez da e vo sortiranje so ciklusi
    }
    sortiranje(c,n);
    cout<<vkupno_vremetraenje(c,n);
    return 0;
}
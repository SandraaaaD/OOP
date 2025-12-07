/*#include <iostream>
#include <cmath>
using namespace std;

struct Fakultet
{
    char ime[10];
    char skrateno_ime[10];
    int br_studenti;
};

struct Univerzitet
{
    char ime[10];
    int br_fakluteti; // dali treba?
    Fakultet fakultet[100];
};

void read_fakultet(Fakultet * fakultet)
{
    cin>>fakultet->ime>>fakultet->skrateno_ime>>fakultet->br_studenti;
}

void print_fakultet(Fakultet fakultet)
{
    cout<<fakultet.ime<<" "<<fakultet.skrateno_ime<<" "<<fakultet.br_studenti<<endl;
}

void read_univerzitet(Univerzitet * univerzitet)
{
    cin>>univerzitet->ime>>univerzitet->br_fakluteti;
    for(int i=0;i<univerzitet->br_fakluteti;i++)
        read_fakultet(&univerzitet->fakultet[i]);
}

void print_univerzitet(Univerzitet univerzitet)
{
    cout<<univerzitet.ime<<" "<<univerzitet.br_fakluteti<<endl;
    for(int i=0;i<univerzitet.br_fakluteti;i++)
        print_fakultet(univerzitet.fakultet[i]);
    cout<<endl;
}

void sortiranje_fakulteti(Fakultet fakultet[], int n)
{
    for(int i=0;i<n;i++)
    {
        if(fakultet[i].br_studenti>fakultet[i+1].br_studenti) //so < ne raboti why?
            swap(fakultet[i],fakultet[i+1]);
    }
}

void sortiranje_univerziteti(Univerzitet univerzitet[],int n)
{
    int vkupno_studenti[100];
    for(int i=0;i<n;i++)
    {
        vkupno_studenti[i]=0;
        for(int j=0;j<univerzitet[i].br_fakluteti;j++)
            vkupno_studenti[i]+=univerzitet[i].fakultet[j].br_studenti;
    }

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<univerzitet[i].br_fakluteti;j++)
        {
            sortiranje_fakulteti(univerzitet[i].fakultet,univerzitet[i].br_fakluteti);
        }
    }

    for(int k=0;k<n;k++)
    {
        if(vkupno_studenti[k]>vkupno_studenti[k+1]) //so < ne raboti why?
            swap(univerzitet[k],univerzitet[k+1]);

    }
}


int main()
{
    int n;
    cin>>n;
    Univerzitet univerzitet[100];
    for(int i=0;i<n;i++)
    {
        read_univerzitet(&univerzitet[i]);
    }


    sortiranje_univerziteti(univerzitet,n);

    for(int i=0;i<n;i++)
    {
        print_univerzitet(univerzitet[i]);
    }
    return 0;
}*/

#include <iostream>
#include <cmath>
using namespace std;

struct Fakultet
{
    char ime[100];
    char skrateno_ime[10];
    int br_studenti;
};

struct Univerzitet
{
    char ime[10];
    int br_fakluteti; // dali treba?
    Fakultet fakultet[100];
    int vkupno_studenti=0;
};

void read_fakultet(Fakultet * fakultet)
{
    cin>>fakultet->ime>>fakultet->skrateno_ime>>fakultet->br_studenti;
}

void print_fakultet(Fakultet fakultet)
{
    cout<<fakultet.ime<<" "<<fakultet.skrateno_ime<<" "<<fakultet.br_studenti<<endl;
}

void read_univerzitet(Univerzitet * univerzitet)
{
    cin>>univerzitet->ime>>univerzitet->br_fakluteti;
    for(int i=0;i<univerzitet->br_fakluteti;i++)
        read_fakultet(&univerzitet->fakultet[i]);
}

void print_univerzitet(Univerzitet univerzitet)
{
    cout<<univerzitet.ime<<" "<<univerzitet.br_fakluteti<<endl;
    for(int i=0;i<univerzitet.br_fakluteti;i++)
        print_fakultet(univerzitet.fakultet[i]);
    cout<<endl;
}

void sortiranje_fakulteti(Univerzitet univerzitet[],int n)
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<univerzitet[i].br_fakluteti-1;j++)
        {
            if(univerzitet[i].fakultet[j].br_studenti<univerzitet[i].fakultet[j+1].br_studenti)
                swap(univerzitet[i].fakultet[j],univerzitet[i].fakultet[j+1]);
        }
    }
}





void sortiranje_univerziteti(Univerzitet univerzitet[],int n)
{
    sortiranje_fakulteti(univerzitet,n);
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<univerzitet[i].br_fakluteti;j++)
            univerzitet[i].vkupno_studenti+=univerzitet[i].fakultet[j].br_studenti;
    }

    for(int i=0;i<n-1;i++) //najden probl (probaj so dodaenoto -i bez to)
    {
        if(univerzitet[i].vkupno_studenti<univerzitet[i+1].vkupno_studenti) //so < ne raboti why?
            swap(univerzitet[i],univerzitet[i+1]);
    }
}




int main()
{
    int n;
    cin>>n;
    Univerzitet univerzitet[100];
    for(int i=0;i<n;i++)
    {
        read_univerzitet(&univerzitet[i]);
    }


    sortiranje_univerziteti(univerzitet,n);

    for(int i=0;i<n;i++)
    {
        print_univerzitet(univerzitet[i]);
    }
    return 0;
}
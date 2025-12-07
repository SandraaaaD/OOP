/*#include <iostream>
#include <cstring>
using namespace std;

typedef struct Students
{
    char ime[10];
    char prezime[10];
    char indeks[7];
    int poeni[5];
}Students;

void vnesvanje(Students * s)
{
    cin>>s->ime>>s->prezime>>s->indeks;
    for(int i=0;i<4;i++)
        cin>>s->poeni[i];
}

void prva_golema(char * zbor)
{
    zbor[0]=toupper(zbor[0]);
}

void dr_mali(char * zbor)
{
    for(int i=1;i< strlen(zbor);i++)
        zbor[i]=tolower(zbor[i]);
}

float average(int a[5])
{
    float prosek=0;
    for(int i=0;i<4;i++)
        prosek+=a[i];
    prosek/=4;
    return prosek;

}
void pecatenje(Students s)
{
    prva_golema(s.ime);
    dr_mali(s.ime);
    prva_golema(s.prezime);
    dr_mali(s.prezime);
    float prosek=average(s.poeni);

    cout<<s.ime<<" "<<s.prezime<<" "<<s.indeks<<endl;
    for(int i=0;i<4;i++)
        cout<<s.poeni[i]<<" ";
    cout<<endl;
    cout<<prosek;
}
int main()
{
    Students s;
    vnesvanje(&s);
    pecatenje(s);
    return 0;
}*/

#include <iostream>
#include <cstring>
using namespace std;

struct Students
{
    char ime[10];
    char prezime[10];
    char indeks[7];
    int br_otc;
    int poeni[100];
};

void vnesvanje(Students * s)
{
    cin>>s->ime>>s->prezime>>s->indeks>>s->br_otc;
    for(int i=0;i<s->br_otc;i++)
        cin>>s->poeni[i];
}

void prva_golema(char * zbor)
{
    zbor[0]=toupper(zbor[0]);
}

void dr_mali(char * zbor)
{
    for(int i=1;i< strlen(zbor);i++)
        zbor[i]=tolower(zbor[i]);
}

float average(Students s)
{
    float prosek=0;
    for(int i=0;i<s.br_otc;i++)
        prosek+=s.poeni[i];
    prosek/=s.br_otc;
    return prosek;
}

void sortiranje(Students s[],int n) //Students *s
{
    //Students temp;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n-1-i;j++)
        {
            if(average(s[j])> average(s[j+1]))
                swap(s[j],s[j+1]);
        }
    }
}
void pecatenje(Students s)
{
    prva_golema(s.ime);
    dr_mali(s.ime);
    prva_golema(s.prezime);
    dr_mali(s.prezime);
    float prosek=average(s);

    cout<<s.ime<<" "<<s.prezime<<" "<<s.indeks<<endl;
    cout<<s.br_otc<<endl;
    for(int i=0;i<s.br_otc;i++)
        cout<<s.poeni[i]<<" ";
    cout<<endl;
    cout<<prosek;
    cout<<endl;
}
int main()
{
    Students s[100];
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        vnesvanje(&s[i]);
    }

    sortiranje(s,n);

    for(int i=0;i<n;i++)
    {
        pecatenje(s[i]);
    }
    return 0;
}
#include <iostream>
using namespace std;

struct Skilift
{
    char ime[15];
    int br_korisnici;
    bool funkcionira;
};

struct Skicentar
{
    char ime[15];
    char drzhava[20];
    int br_skiliftori;
    Skilift skiliftovi[20];
};

void read_skilift(Skilift *s_l)
{
    cin>>s_l->ime>>s_l->br_korisnici>>s_l->funkcionira;
}

void print_skilift(Skilift s_l)
{
    cout<<s_l.ime<<" "<<s_l.br_korisnici<<" "<<s_l.funkcionira<<endl;
}

void read_skicentar(Skicentar *s_c)
{
    cin>>s_c->ime>>s_c->drzhava>>s_c->br_skiliftori;
    for(int i=0;i<s_c->br_skiliftori;i++)
        read_skilift(&s_c->skiliftovi[i]);
}

void print_skicentar(Skicentar s_c)
{
    cout<<s_c.ime<<" "<<s_c.drzhava<<" "<<s_c.br_skiliftori<<endl;
    for(int i=0;i<s_c.br_skiliftori;i++)
        print_skilift(s_c.skiliftovi[i]);
}


void Najgolem_Kapacitet(Skicentar s_c[],int n)
{
    int korisnici;
    Skicentar max=s_c[0];
    int max_korisnici;
    for(int i=0;i<n;i++) //za centri
    {
        korisnici=0;
        for(int j=0;j<s_c->br_skiliftori;j++)
        {
            if(s_c[i].skiliftovi[j].funkcionira==1)
                korisnici+=s_c[i].skiliftovi[j].br_korisnici;
        }


        if(i==0)
        {
            max_korisnici=korisnici;
            max=s_c[i];
        }

        else if(korisnici>max_korisnici || (korisnici == max_korisnici && s_c[i].br_skiliftori > max.br_skiliftori))
        {
            max_korisnici=korisnici;
            max=s_c[i];
        }
        /*else if(korisnici==max_korisnici)
        {
            if(s_c[i].br_skiliftori>max.br_skiliftori)
            {
                max_korisnici=korisnici;
                max=s_c[i];
            }
        }*/
    }
    cout<<max.ime<<" "<<max.drzhava<<" "<<korisnici<<endl;
}

/*int main()
{
    Skicentar s_c[100];
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        read_skicentar(&s_c[i]);
    }

    Najgolem_Kapacitet(s_c,n);
    return 0;
}*/

int main()
{
    int i, j, n, broj;
    Skicentar sc[20];
    scanf("%d", &n);
    for (i = 0; i < n; i++){
        //printf("Ime:");
        scanf("%s", sc[i].ime);
        //printf("\nDrzava:");
        scanf("%s", sc[i].drzhava);
        scanf("%d", &sc[i].br_skiliftori);

        for (j = 0; j < sc[i].br_skiliftori; j++){
            scanf("%s", sc[i].skiliftovi[j].ime);
            scanf("%d", &sc[i].skiliftovi[j].br_korisnici);
            scanf("%d", &sc[i].skiliftovi[j].funkcionira);
        }
    }
    Najgolem_Kapacitet(sc, n);

    return 0;
}

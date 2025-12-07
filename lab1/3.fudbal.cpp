#include <iostream>
#include <cmath>
using namespace std;

struct Player
{
    char ime[10];
    int br_dres;
    int br_golovi;
};

struct Team
{
    char ime[10];
    Player igrachi[100]; //11se
};

void read_player(Player * igrach)
{
    cin>>igrach->ime>>igrach->br_dres>>igrach->br_golovi;
}

void read_team(Team * tim)
{
    cin>>tim->ime;
    for(int i=0;i<11;i++)
        read_player(&tim->igrachi[i]);
}

void print_player(Player igrach)
{
    cout<<igrach.ime<<" "<<igrach.br_dres<<" "<<igrach.br_golovi<<endl;
}

void print_team(Team tim)
{
    cout<<tim.ime<<endl;
    for(int i=0;i<<1;i++)
        print_player(tim.igrachi[i]);
}

void BestFootballTeam(Team tim[],int n)
{
    Team najdobar; //=tim[0];
    int vk_golovi,max_golovi=0;
    for(int i=0;i<n;i++)
    {
        vk_golovi=0;
        for(int j=0;j<11;j++)
        {
            vk_golovi+=tim[i].igrachi[j].br_golovi; //vtet
        }
        if(vk_golovi>max_golovi)
        {
            max_golovi=vk_golovi;
            najdobar=tim[i];
        }
    }
    print_team(najdobar);
}
int main()
{
    int n;
    cin>>n;
    Team tim[100];
    for(int i=0;i<n;i++)
    {
        read_team(&tim[i]);
    }

    BestFootballTeam(tim,n);
    return 0;
}

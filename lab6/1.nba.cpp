#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class NBAPlayer
{
protected:
    char *ime;
    char tim[40];
    double prosek_poeni;
    double prosek_aasistencii;
    double prosek_skokovi;

    void copy(const NBAPlayer & other)
    {
        this->ime=new char[strlen(other.ime)+1];
        strcpy(this->ime,other.ime);
        strcpy(this->tim,other.tim);
        this->prosek_poeni=other.prosek_poeni;
        this->prosek_aasistencii=other.prosek_aasistencii;
        this->prosek_skokovi=other.prosek_skokovi;
    }

public:
    NBAPlayer(char *ime=" ", char *tim=" ", double prosek_poeni=0.0, double prosek_aasistencii=0.0, double prosek_skokovi=0.0)
    {
        this->ime=new char[strlen(ime)+1];
        strcpy(this->ime,ime);
        strcpy(this->tim,tim);
        this->prosek_poeni=prosek_poeni;
        this->prosek_aasistencii=prosek_aasistencii;
        this->prosek_skokovi=prosek_skokovi;
    }

    NBAPlayer(const NBAPlayer & other)
    {
        copy(other);
    }

    NBAPlayer & operator = (const NBAPlayer & other)
    {
        if(this!=&other)
        {
            delete [] ime;
            copy(other);
        }
        return *this;
    }

    ~NBAPlayer()
    {
        delete [] ime;
    }

    double rating()
    {
        return prosek_poeni*45/100 + prosek_aasistencii*30/100 + prosek_skokovi*25/100;
    }

    void print()
    {
        cout<<ime<<"-"<<tim<<endl;
        cout<<"Points: "<<prosek_poeni<<endl;
        cout<<"Assists: "<<prosek_aasistencii<<endl;
        cout<<"Rebounds: "<<prosek_skokovi<<endl;
        cout<<"Rating: "<<rating()<<endl;
    }

};

class AllStarPlayer :public NBAPlayer
{
private:
    double prosek_poeni_star;
    double prosek_aasistencii_star;
    double prosek_skokovi_star;
public:
    AllStarPlayer(char *ime=" ", char *tim=" ", double prosek_poeni=0.0, double prosek_aasistencii=0.0, double prosek_skokovi=0.0,double prosek_poeni_star=0.0, double prosek_aasistencii_star=0.0, double prosek_skokovi_star=0.0) : NBAPlayer(ime,tim,prosek_poeni,prosek_aasistencii,prosek_skokovi)
    {
        this->prosek_poeni_star=prosek_poeni_star;
        this->prosek_aasistencii_star=prosek_aasistencii_star;
        this->prosek_skokovi_star=prosek_skokovi_star;
    }

    AllStarPlayer(const NBAPlayer & other,double prosek_poeni_star=0.0, double prosek_aasistencii_star=0.0, double prosek_skokovi_star=0.0) : NBAPlayer(other)
    {
        this->prosek_poeni_star=prosek_poeni_star;
        this->prosek_aasistencii_star=prosek_aasistencii_star;
        this->prosek_skokovi_star=prosek_skokovi_star;
    }

    AllStarPlayer(const AllStarPlayer & other) :NBAPlayer(other)
    {
        this->prosek_poeni_star=other.prosek_poeni_star;
        this->prosek_aasistencii_star=other.prosek_aasistencii_star;
        this->prosek_skokovi_star=other.prosek_skokovi_star;
    }

    AllStarPlayer & operator = (const AllStarPlayer & other)
    {
        if(this != &other)
        {
            delete [] ime;
            copy(other);
            this->prosek_poeni_star=other.prosek_poeni_star;
            this->prosek_aasistencii_star=other.prosek_aasistencii_star;
            this->prosek_skokovi_star=other.prosek_skokovi_star;
        }
        return *this;
    }

    ~AllStarPlayer()
    {
        delete [] ime;
    }

    double allStarRating()
    {
        return prosek_poeni_star*45/100 + prosek_aasistencii_star*30/100 + prosek_skokovi_star*25/100;
    }

    double rating()
    {
        return NBAPlayer::rating() + allStarRating();
    }

    void print()
    {
        NBAPlayer::print();
        cout<<"All Star Rating: "<<allStarRating()<<endl;
        cout<<"New Rating: "<<rating()<<endl;
    }
};

int main()
{
    NBAPlayer n("Kobi","Lakers",20.2,30,40); //9.09 9 10   = 28.09 tochno
    n.print();
    cout<<endl;
    AllStarPlayer an(n,60.5,70,80.3); // 27.225 21 20.075 = 68.3
    an.print();
    return 0;
}

/*int main ()
{
    char name[50];
    char team[40];
    double points;
    double assists;
    double rebounds;
    double allStarPoints;
    double allStarAssists;
    double allStarRebounds;

    NBAPlayer * players = new NBAPlayer[5];
    AllStarPlayer * asPlayers = new AllStarPlayer[5];
    int n;
    cin >> n;

    if (n == 1) {

        cout << "NBA PLAYERS:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 5; ++i) {
            cin >> name >> team >> points >> assists >> rebounds;
            players[i] = NBAPlayer(name,team,points,assists,rebounds);
            players[i].print();
        }
    }
    else if (n == 2) {

        for (int i=0; i < 5; ++i){
            cin >> name >> team >> points >> assists >> rebounds;
            cin >> allStarPoints >> allStarAssists >> allStarRebounds;
            players[i] = NBAPlayer(name,team,points,assists,rebounds);
            asPlayers[i] = AllStarPlayer(players[i],allStarPoints,allStarAssists,allStarRebounds);
        }

        cout << "NBA PLAYERS:" << endl;
        cout << "=====================================" << endl;
        for (int i=0; i < 5; ++i)
            players[i].print();

        cout << "ALL STAR PLAYERS:" << endl;
        cout << "=====================================" << endl;
        for (int i=0; i < 5; ++i)
            asPlayers[i].print();

    }
    else if (n == 3) {

        for (int i=0; i < 5; ++i){
            cin >> name >> team >> points >> assists >> rebounds;
            cin >> allStarPoints >> allStarAssists >> allStarRebounds;
            asPlayers[i] = AllStarPlayer(name, team, points, assists, rebounds,
                                         allStarPoints,allStarAssists,allStarRebounds);
        }
        cout << "ALL STAR PLAYERS:" << endl;
        cout << "=====================================" << endl;
        for (int i=0; i < 5; ++i)
            asPlayers[i].print();

    }

    delete [] players;
    delete [] asPlayers;
}*/
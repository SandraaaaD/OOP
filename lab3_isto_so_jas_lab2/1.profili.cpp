#include<iostream>
#include <cstring>
#include <cmath>
using namespace std;


class Achivement
{
    char ime[100];
    char deskripcija[100];
    static int TOTAL_USER_ACHIEVMENTS;
public:
    Achivement(char ime[]="GoldMedal",char deskripcija[]="Mnogu igram")
    {
        strcpy(this->ime,ime);
        strcpy(this->deskripcija,deskripcija);
    }

    Achivement(const Achivement &other)
    {
        strcpy(this->ime,other.ime);
        strcpy(this->deskripcija,other.deskripcija);
    }

    void print_archievment()
    {
        cout<<ime<<endl;
        cout<<deskripcija<<endl;
    }

    void incerementTotalUserAchievmet()
    {
        TOTAL_USER_ACHIEVMENTS++;
    }

    static int get_total()
    {
        return TOTAL_USER_ACHIEVMENTS;
    }

    friend class UserProfile;
};

int Achivement::TOTAL_USER_ACHIEVMENTS=0;


class UserProfile
{
    char ime[100];
    Achivement achievments[100];
    int n=0;
public:

    UserProfile()
    {
        strcpy(this->ime,"Sandra");
    }

    UserProfile(char ime[])
    {
        strcpy(this->ime,ime);
    }

    void print_userprofile()
    {
        cout<<ime;
    }

    void addAchievment(const Achivement &achivement)
    {
        achievments[n]=achivement;
        achievments[n].incerementTotalUserAchievmet();
        n++;
    }

    friend void showAchievmentsProgress(UserProfile profiles[],int n,Achivement achievments[],int m);
};

void showAchievmentsProgress(UserProfile profiles[],int n,Achivement achievments[],int m)
{
    for(int i=0;i<m;i++)
    {
        achievments[i].print_archievment();
        cout<<achievments[i].get_total();

        cout<<achievments[i].get_total()*100.0/n*m;
    }
}
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Team
{
    char *name;
    char *stadium;
    char *city;


    void copy(const Team & other)
    {
        this->name=new char[strlen(other.name)+1]; //dali mora so this
        strcpy(this->name,other.name);

        this->stadium=new char[strlen(other.stadium)+1]; //dali mora so this
        strcpy(this->stadium,other.stadium);

        this->city=new char[strlen(other.city)+1]; //dali mora so this
        strcpy(this->city,other.city);
    }
public:
    Team(char *name=" ", char *stadium=" ", char *city=" ")
    {
        this->name=new char[strlen(name)+1]; //dali mora so this
        strcpy(this->name,name);

        this->stadium=new char[strlen(stadium)+1]; //dali mora so this
        strcpy(this->stadium,stadium);

        this->city=new char[strlen(city)+1]; //dali mora so this
        strcpy(this->city,city);
    }

    Team(const Team & other)
    {
        copy(other);
    }

    Team & operator = (const Team & other)
    {
        if(this!=&other) //this tie cel obj
        {
            delete [] name;
            delete [] stadium; //mozhi i ovie so fja vo private so void
            delete [] city;

            copy(other);
        }
        return *this; //tuka so pokazhuvach za da ja vrati
    }

    ~Team()
    {
        delete [] name;
        delete [] stadium;
        delete [] city;
    }

    friend ostream & operator<< (ostream & out,const Team team)
    {
        return out<<team.name<<" "<<team.stadium<<" "<<team.city<<endl;
    }
};

int main()
{
    int size=0;
    int capacity;
    cin>>capacity;
    //Team teams[100];
    Team *teams=new Team[capacity]; //direk tuka za da ne zaboram
    char name[100];
    char stadium[100];
    char city[100];

    for(int i=0;i<capacity;i++)
    {
        cin>>name>>stadium>>city;
        teams[i]=Team(name,stadium,city); //tuka ke padni ako nema ednakvo oti e so dinamichka alokacija inaku ke mozheshe i bez
    }

    for(int i=0;i<capacity;i++)
    {
        cout<<teams[i];
    }
    return 0;
}


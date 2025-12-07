#include <iostream>
#include <cstring>
using namespace std;
class UserProfile;
class Achievement
{
    char ime[100];
    char deskripcija[100];
    static int totalUserAchievements;
public:
    Achievement(char *ime=" ", char *deskripcija=" ")
    {
        strcpy(this->ime,ime);
        strcpy(this->deskripcija,deskripcija);
    }

    Achievement(const Achievement & other)
    {
        strcpy(ime,other.ime);
        strcpy(deskripcija,other.deskripcija);
    }

    Achievement & operator = (const Achievement & other)
    {
        strcpy(ime,other.ime);
        strcpy(deskripcija,other.deskripcija);
    }

    void print()
    {
        cout<<ime<<endl;
        cout<<deskripcija<<endl;
    }

    static void incrementTotalUserAchievements() {
        totalUserAchievements++;
    }

    const char *getIme() const;

    const char *getDeskripcija() const;

    static int getTotalUserAchievements();

    friend void showAchievementsProgress(UserProfile profiles[], int n, Achievement achievements[], int m);
};

int Achievement::totalUserAchievements = 0;

const char *Achievement::getIme() const {
    return ime;
}

const char *Achievement::getDeskripcija() const {
    return deskripcija;
}

int Achievement::getTotalUserAchievements() {
    return totalUserAchievements;
}

/*const char *Achievement::getIme() const {
    return ime;
}

const char *Achievement::getDeskripcija() const {
    return deskripcija;
}

int Achievement::getTotalUserAchievements() {
    return totalUserAchievements;
}*/

class UserProfile
{
    char *ime;
    Achievement *achievments;
    int br_achievments;

    void copy(const UserProfile &other)
    {
        this->ime=new char[strlen(other.ime)+1];
        strcpy(this->ime,other.ime);
        this->br_achievments=other.br_achievments;
        achievments=new Achievement[br_achievments];
        for(int i=0;i<other.br_achievments;i++)
        {
            this->achievments[i]=other.achievments[i];
        }
    }

public:
    UserProfile(char *ime=" ")
    {
        this->ime=new char[strlen(ime)+1];
        strcpy(this->ime,ime);
        br_achievments=0;
        achievments=new Achievement[br_achievments];
    }

    UserProfile(const UserProfile &other)
    {
        copy(other);
    }

    UserProfile & operator = (const UserProfile &other)
    {
        if(this!=&other)
        {
            delete [] ime;
            delete [] achievments;
            copy(other);
        }
        return *this;
    }

    ~UserProfile()
    {
        delete [] ime;
        delete [] achievments;
    }

    void addAchievement(const Achievement& achievement)
    {
        Achievement *temp=new Achievement[br_achievments+1];
        for(int i=0;i<br_achievments;i++)
        {
            temp[i]=achievments[i];
        }

        temp[br_achievments]=achievement;
        br_achievments++;

        delete [] achievments;
        achievments=temp;

        Achievement::incrementTotalUserAchievements();
    }

    void print()
    {
        //dopishija
    }

    friend void showAchievementsProgress(UserProfile profiles[], int n, Achievement achievements[], int m);
};

void showAchievementsProgress(UserProfile profiles[], int n, Achievement achievements[], int m)
{
    for(int i=0;i<n;i++)
    {
        int brojac=0;
        achievements[i].print();
        for(int j=0;j<n;j++)
        {
            for(int k=0;k<profiles[i].br_achievments;k++)
            {
                if(strcmp(profiles[i].achievments[k].getIme(),achievements[i].getIme())==0)
                    brojac++;

            }
        }

        cout<<"---Percentage of users who have this achievement: "<<brojac*100/n<<endl;
    }
    cout<<"------Average completion rate of the game: "<<Achievement::totalUserAchievements;
}




/*int main() {
    char testcase[100];
    cin.getline(testcase, 100);

    int n;
    cin >> n;
    cin.ignore();

    char ignore[100];
    cin.getline(ignore, 100);
    UserProfile users[100];
    for (int i = 0; i < n; ++i) {
        char name[100];
        cin >> name;
        users[i] = UserProfile(name);
    }

    int m;
    cin >> m;
    cin.ignore();

    cin.getline(ignore, 100);
    Achievement achievements[100];
    for (int i = 0; i < m; ++i) {
        char name[100], description[100];
        cin.getline(name, 100);
        cin.getline(description, 100);
        achievements[i] = Achievement(name, description);
    }

    int k;
    cin >> k;
    cin.ignore();

    cin.getline(ignore, 100);
    for (int i = 0; i < k; ++i) {
        int numUser, numAchievement;
        cin >> numUser >> numAchievement;
        numUser -= 1;
        numAchievement -= 1;
        users[numUser].addAchievement(achievements[numAchievement]);
    }

    if (testcase[8] == 'A') {  // Testing Achievement methods.
        for (int i = 0; i < m; ++i) {
            achievements[i].print();
        }
        Achievement::incrementTotalUserAchievements();
    } else if (testcase[8] == 'U') {  // Testing UserProfile methods.
        for (int i = 0; i < n; ++i) {
            users[i].print();
        }
    } else {  // Testing showAchievementsProgress function.
        showAchievementsProgress(users, n, achievements, m);
    }

    return 0;
}*/


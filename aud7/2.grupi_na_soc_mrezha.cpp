#include<iostream>
#include <iomanip>
#include <cstring>
#include <string>
#include <cmath>
using namespace std;

class User {
    char *username;
    char *companyName;
    int position;

    void copy(const User &u) {
        this->username = new char[strlen(u.username) + 1];
        strcpy(this->username, u.username);
        this->companyName = new char[strlen(u.companyName) + 1];
        strcpy(this->companyName, u.companyName);
        this->position = u.position;
    }

public:
    User(char *username = "", char *companyName = "", int position = 0) {
        this->username = new char[strlen(username) + 1];
        strcpy(this->username, username);
        this->companyName = new char[strlen(companyName) + 1];
        strcpy(this->companyName, companyName);
        this->position = position;
    }

    User(const User &u) {
        copy(u);
    }

    User &operator=(const User &u) {
        if (this != &u) {
            delete[] username;
            delete[] companyName;
            copy(u);
        }
        return *this;
    }

    ~User() {
        delete[] username;
        delete[] companyName;
    }

    char *getUsername() const {
        return username;
    }

    void setUsername(char *username) {
        this->username = new char[strlen(username) + 1];
        strcpy(this->username, username);
    }

    char *getCompanyName() const {
        return companyName;
    }

    void setCompanyName(char *companyName) {
        this->companyName = new char[strlen(companyName) + 1];
        strcpy(this->companyName, companyName);
    }

    int getPosition() const {
        return position;
    }

    void setPosition(int position) {
        this->position = position;
    }


    friend ostream &operator<<(ostream &os, const User &user) {
        return os << "Username: " << user.username
                  << " Company name: " << user.companyName
                  << " Position: " << user.position;
    }

    friend istream &operator>>(istream &in, User &user) {
        return in >> user.username >> user.companyName >> user.position;
    }

    bool operator==(User &u) {
        return strcmp(this->username,u.username)==0;
    }
};

class Group
{
protected:
    User *users;
    int br_users;
    string ime;

    void copy(const Group & other)
    {
        this->br_users=other.br_users;
        users=new User[other.br_users];
        for(int i=0;i<other.br_users;i++)
            this->users[i]=other.users[i];
        this->ime=other.ime;
    }

public:
    /*Group()
    {
        br_users=0;
        ime="Sandra";
    }
    Group(string ime)
    {
        //this->br_users=br_users;
        users=new User[br_users];
        for(int i=0;i<br_users;i++)
            this->users[i]=users[i];
        this->ime=ime;
    }*/

    Group(string ime)
    {
        this->br_users=0;
        this->users=new User[br_users];
        this->ime=ime;
    }

    Group(const Group & other)
    {
        copy(other);
    }

    Group & operator =(const Group & other)
    {
        if(this!=&other)
        {
            delete [] users;
            copy(other);
        }
        return *this;
    }

    ~Group()
    {
        delete [] users;
    }

    virtual void addMember (User & u)
    {
        bool dodadi=true;
        for(int i=0;i<br_users;i++)
        {
            if(strcmp(users[i].getUsername(),u.getUsername())==0)
            {
                dodadi= false;
                break;
            }
        }

        if(dodadi)
        {
            User *temp=new User[br_users+1];
            for(int i=0;i<br_users;i++)
            {
                temp[i]=users[i];
            }

            temp[br_users]=u;
            br_users++;

            delete [] users;
            users=temp;
        }
    }

    double prosek_pozicii()
    {
        double prosek =0;
        for(int i=0;i<br_users;i++)
            prosek+=users[i].getPosition();
        return prosek/double(br_users);
    }

    virtual double rating()
    {
        return (10 - prosek_pozicii()) * br_users / 100;
    }

    friend ostream & operator << (ostream & out,Group g)
    {
        out<<"Group: "<<g.ime<<endl;
        out<<"Members: "<<g.br_users<<endl;
        out<<"Rating: "<<g.rating()<<endl;
        for(int i=0;i<g.br_users;i++)
            out<<g.users[i];
        return out;
    }


};


class PrivateGroup :public Group
{
    int kapacitet=10;
public:

    PrivateGroup(string ime) :Group(ime)
    {

    }

    PrivateGroup(const PrivateGroup & other) :Group(other)
    {

    }

    PrivateGroup & operator =(const PrivateGroup & other) //razgledaj
    {
        if(this!=&other)
        {
            delete [] users;
            Group::operator=(other);
        }
        return *this;
    }


    ~PrivateGroup()
    {
        delete [] users;
    }


    virtual void addMember (User & u) //probaj i so break
    {
        bool dodadi=true;
        for(int i=0;i<br_users;i++)
        {
            if(users[i]==u)
            {
                dodadi= false;
                break;
            }
        }

        if(dodadi)
        {
            User *temp=new User[br_users+1];
            for(int i=0;i<br_users;i++)
            {
                temp[i]=users[i];
            }

            temp[br_users]=u;
            br_users++;

            delete [] users;
            users=temp;
        }
    }

    virtual double rating()
    {
        return (10 - prosek_pozicii()) * (br_users / kapacitet)*0.8;
    }

    void setCapacity(int k)
    {
        kapacitet = k;
    }

    friend ostream &operator<<(ostream &out, const PrivateGroup &g) {
        out << "Private ";
        Group group(g);
        out << group;
        return out;
    }


};

int main() {

    cout << "INTEGRATION TEST" << endl;
    char name[50];
    int nGroups;
    cin >> nGroups;
    Group **groups = new Group *[nGroups];
    for (int i = 0; i < nGroups; i++) {
        int type;
        cin >> type;
        cin >> name;
        if (type == 1) { //normal group
            groups[i] = new Group(name);
        } else { //private group
            groups[i] = new PrivateGroup(name);
        }
        int nUsers;
        cin >> nUsers;
        for (int j = 0; j < nUsers; j++) {
            User u;
            cin >> u;

            groups[i]->addMember(u);

        }
    }

    cout << "BEFORE CHANGE OF PRIVATE GROUP COEFFICIENT" << endl;
    for (int i = 0; i < nGroups; ++i) {
        cout << *groups[i];
    }
    /*PrivateGroup::setCapacity(15);
    cout << "AFTER CHANGE OF PRIVATE GROUP COEFFICIENT" << endl;
    for (int i = 0; i < nGroups; ++i) {
        cout << *groups[i];
    }*/

}
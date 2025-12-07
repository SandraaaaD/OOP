#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Animal
{
protected:
    char name[10];

public:
    Animal(char *name)
    {
        strcpy(this->name,name);
    }

    virtual void make_sound()
    {
        cout<<name<<" is making the sound bla"<<endl;
    }
};

class Dog :public Animal
{
public:
    Dog(char *name) : Animal(name)
    {

    }

    virtual void make_sound()
    {
        cout<<name<<" is making the sound afaf"<<endl;
    }
};

int main()
{
    /*Animal *animal=new Animal("simba");
    animal->make_sound();
    Animal *dog= new Dog("kuci");
    dog->make_sound();

*/

    //so niza
    Animal **animals = new Animal * [2];
    animals[0]=new Animal("simba");
    animals[1]=new Dog("kuci");

    for(int i=0;i<2;i++)
        animals[i]->make_sound();



    //so vcitvanje
    int n,tip;
    char ime[10];
    cin>>n;
    Animal **animals2 = new Animal * [n];
    for(int i=0;i<n;i++)
    {
        cin>>tip>>ime;
        if(tip==1)
            animals2[i]=new Animal(ime);
        else
            animals2[i]=new Dog(ime);
    }

    for(int i=0;i<2;i++)
        animals2[i]->make_sound();
}

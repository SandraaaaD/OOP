#include<iostream>
#include <iomanip>
#include <cstring>
#include <string>
#include <cmath>
using namespace std;

class MaticenLenghtNotValid
{
    string embg; //not valid embg
public:
    MaticenLenghtNotValid(const string &embg)
    {
        this->embg=embg;
    }

    void message()
    {
        cout<<"EMBG "<<embg<<" must be 13 digits long."<<endl;
    }
};

class MaticenImaBukvi{
private:
    string embg;
public:
    MaticenImaBukvi(string embg)
    {
        this->embg=embg;
    }

    void message()
    {
        cout<<"EMBG "<<embg<<" must contain only digits."<<endl;
    }
};

class Citizen
{
    string ime;
    string embg;
public:
    Citizen(string ime="",string embg="")
    {
        if(embg.size()!=13)
        {
            throw MaticenLenghtNotValid(embg);
        }

        for(int i=0;i<embg.length();i++)
        {
            if(!isdigit(embg[i]))
            {
                throw MaticenImaBukvi(embg);
            }
        }
        this->ime=ime;
        this->embg=embg;
    }


};

int main(){
    string name,embg;
    cin>>name>>embg;
    try
    {
        Citizen Sandra(name,embg);
        cout<<"Created";
    }
    catch (MaticenLenghtNotValid & e)
    {
        e.message();
    }
    catch(MaticenImaBukvi & e)
    {
        e.message();
    }
};
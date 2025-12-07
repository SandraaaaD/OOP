#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Fraction
{
    int broitel;
    int imenitel;

public:
    Fraction(int broitel=1,int imenitel=1)
    {
        this->broitel=broitel;
        this->imenitel=imenitel;
    }

    friend istream & operator >> (istream & in,Fraction & f) //cin
    {
        in >> f.broitel >>f.imenitel;
        return in;
    }

    friend ostream & operator << (ostream & out,const Fraction & f) //cout
    {
        out << f.broitel <<"/"<< f.imenitel<<endl;
        return out;
    }

    Fraction operator + (Fraction & other)
    {
        return Fraction(this->broitel*other.imenitel+other.broitel*this->imenitel, this->imenitel*other.imenitel);
    }

    Fraction operator - (Fraction & other)
    {
        return Fraction(this->broitel*other.imenitel-other.broitel*this->imenitel, this->imenitel*other.imenitel);
    }

    Fraction operator * (Fraction & other)
    {
        return Fraction(this->broitel*other.broitel, this->imenitel*other.imenitel);
    }

    bool operator < (const Fraction & other)
    {
        return (this->broitel*other.imenitel < other.broitel* this->imenitel);
    }

    bool operator >= (const Fraction & other)
    {
        return (this->broitel*other.imenitel >= other.broitel* this->imenitel);
    }

    Fraction operator += (Fraction & other)
    {
        this->broitel=this->broitel*other.imenitel+other.broitel*this->imenitel;
        this->imenitel=this->imenitel*other.imenitel;
        return *this;
    }

};

int main()
{
    Fraction f1,f2,f3;
    cin>>f1>>f2>>f3;
    cout<<f1<<f2<<f3;
    cout<<f1+f2;
    cout<<(f1<f2)<<endl;
    cout<<(f1>=f2)<<endl;
    (f1+=f2);
    cout<<f1;
    return 0;
}

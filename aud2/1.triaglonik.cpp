#include <iostream>
#include <cmath>
using namespace std;

class Triagolnik
{
private:
    int a;
    int b;
    int c;
public:
    Triagolnik(int _a=5,int _b=4, int _c=3)
    {
        cout<<"Constructor is called"<<endl;
        a=_a;
        b=_b;
        c=_c;
    }

    ~Triagolnik()
    {
        cout<<"Destructor is called"<<endl;
    }

    int Perimetar()
    {
        return a+b+c;
    }

    float Ploshtina()
    {
        float s=float(a+b+c)/2;
        return sqrt(s*(s-a)*(s-b)*(s-c));
    }

    void print()
    {
        cout<<"Triagolnikot so strani: "<<a<<","<<b<<","<<c<<" ima perimetar "<<Perimetar()<<" i ploshtina "<<Ploshtina()<<endl;
    }


};

int main()
{
    Triagolnik t;
    t.print();
    Triagolnik t1(3,3,3);
    t1.print();

    int a,b,c;
    cin>>a>>b>>c;
    Triagolnik t2(a,b,c);
    t2.print();
    return 0;
}
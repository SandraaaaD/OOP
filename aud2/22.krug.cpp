#include <iostream>
#include <cstring>
using namespace std;

class Krug
{
private:
    float radius;
    const float pi=3.14;
public:

    Krug(float _radius=5)
    {
        radius=_radius;
    }

    float Perimetar()
    {
        return 2* radius*pi;
    }

    float Ploshtina()
    {
        return radius* radius*pi;
    }

    bool ednakvost()
    {
        if(Perimetar()==Ploshtina())
            return true;
        else
            return false;
    }
};

/*bool edn(Krug k) //mozhi i vaka
{
    if(k.Perimetar()==k.Ploshtina())
    {

    }
}*/

int main()
{
    float radius;
    cin>>radius;
    Krug k(radius);
    cout<<k.Ploshtina()<<endl;
    cout<<k.Perimetar()<<endl;
    if(k.ednakvost())
        cout<<"da";
    else
        cout<<"ne";
    return 0;
}

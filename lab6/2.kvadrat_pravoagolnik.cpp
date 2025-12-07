#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Kvadrat
{
protected:
    double a;
public:
    Kvadrat(double a=2)
    {
        this->a=a;
    }

    Kvadrat(const Kvadrat & other)
    {
        this->a=other.a;
    }

    double perimetar ()
    {
        return 4*a;
    }

    double plostina ()
    {
        return a*a;
    }

    void pecati ()
    {
        cout<<"Kvadrat so strana "<<a<<". "<<"Perimetar: "<<perimetar()<<" Ploshtina: "<<plostina()<<endl;
    }


    double perimetar (double nova)                 //dali treba vaka za site
    {
        return 4*nova;
    }

    double plostina (double nova)
    {
        return nova*nova;
    }

    void pecati (double nova)
    {
        cout<<"Kvadrat so strana "<<nova<<". "<<"Perimetar: "<<perimetar()<<" Ploshtina: "<<plostina()<<endl;
    }
};

class Pravoagolnik :public Kvadrat
{
private:
    double x;
    double y;
public:
    Pravoagolnik(double a=2, double x=3, double y=4) : Kvadrat(a)
    {
        this->x=x;
        this->y=y;
    }

    Pravoagolnik(Kvadrat & other, double x=3, double y=4) : Kvadrat(other)
    {
        this->x=x;
        this->y=y;
    }

    Pravoagolnik(const Pravoagolnik & other) : Kvadrat(other)
    {
        this->x=other.x;
        this->y=other.y;
    }

    double perimetar ()
    {
        if(x==y)
        {
            a+=x;
            return Kvadrat::perimetar(a);
        }
        else
        {
            return 2*(a+x) + 2*(a+y);
        }
    }

    double plostina ()
    {
        if(x==y)
        {
            //a=a+x;
            return Kvadrat::plostina(a+x); //ili y koe bilo isti se
        }
        else
        {
            return (a+x)*(a+y);
        }

    }

    void pecati ()
    {
        if(x==y)
        {
            a=a+x;
            Kvadrat::pecati(a); //isto ko gore mozhi seedno
        }
        else
        {
            cout<<"Pravoagolnik so strani "<<a+x<<" i "<<a+y<<". "<<"Perimetar: "<<perimetar()<<" Ploshtina: "<<plostina()<<endl;
        }
    }
};

int main()
{
    Kvadrat k(5);
    k.pecati();
    Pravoagolnik p(5,2,2);
    p.pecati();
    return 0;
}
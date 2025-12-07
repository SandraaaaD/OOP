#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class NegativnaVrednost
{
private:
    float value;
public:
    NegativnaVrednost(float value)
    {
        this->value=value;
    }

    void message()
    {
        cout<<"Visinata "<<value<<" nesmee da bide negativna!!!"<<endl;
    }
};

class GeomTelo
{
protected:
    float visina;

public:
    GeomTelo(float visina)
    {
        if(visina<0)
        {
            throw NegativnaVrednost(visina);
        }
        this->visina=visina;
    }

    GeomTelo(const GeomTelo & other)
    {
        this->visina=other.visina;
    }

    virtual void pecati()=0;
    virtual float volumen()=0;

    float getVisina()
    {
        return visina;
    }

};

class Cilindar :public GeomTelo
{
    float radius;
public:
    Cilindar(float visina, float radius) : GeomTelo(visina)
    {
        if(radius<0)
        {
            throw NegativnaVrednost(radius);
        }

        this->radius=radius;
    }

    Cilindar(const Cilindar & other) : GeomTelo(other)
    {
        this->radius=other.radius;

    }

    virtual float volumen()
    {
        return 2*radius*radius*3.14*visina;
    }

    virtual void pecati()
    {
        cout<<"Cilindar so volumen "<<volumen()<<endl;
    }
};


class Konus :public GeomTelo
{
    float radius;
public:
    Konus(float visina, float radius) : GeomTelo(visina)
    {
        if(radius<0)
        {
            throw NegativnaVrednost(radius);
        }
        this->radius=radius;
    }

    Konus(const Konus & other) : GeomTelo(other)
    {
        this->radius=other.radius;
    }

    virtual float volumen()
    {
        return radius*radius*3.14*visina;
    }

    virtual void pecati()
    {
        cout<<"Konus so volumen "<<volumen()<<endl;

    }
};



class Kvadar :public GeomTelo
{
    float a;
    float b;
public:
    Kvadar(float visina, float a, float b) : GeomTelo(visina)
    {
        if(a<0)
        {
            throw NegativnaVrednost(a);
        }

        if(b<0)
        {
            throw NegativnaVrednost(b);
        }
        this->a=a;
        this->b=b;
    }

    Kvadar(const Kvadar & other) : GeomTelo(other)
    {
        this->a=other.a;
        this->b=other.b;
    }

    virtual float volumen()
    {
        return a*b*visina;
    }

    virtual void pecati()
    {
        cout<<"Kvadar so volumen "<<volumen()<<endl;

    }
};

void teloSoNajgolemVolumen(GeomTelo **tela, int n) //*tela[]
{
    double max=tela[0]->volumen();
    GeomTelo *max_telo=tela[0]; //vidi zoshto *
    for(int i=1;i<n;i++)
    {
        if(tela[i]->volumen()>max)
        {
            max=tela[i]->volumen();
            max_telo=tela[i];
        }
    }
    max_telo->pecati();
}

double getRadius(GeomTelo *g)
{
    Kvadar * castedKvadar=dynamic_cast<Kvadar *>(g);
    if(castedKvadar==0)
        return g->volumen();
    else
        return -1;
}

int brtelasoosnovakrug(GeomTelo **tela, int n)
{
    int brojac=0;
    for(int i=0;i<n;i++)
    {
        if(getRadius(tela[i])!=-1)
            brojac++;
    }
    return brojac;
}

int main()
{
    int n;
    cin>>n;
    GeomTelo ** tela=new GeomTelo * [n];
    int tip;
    float visina;
    float radius;
    float a;
    float b;

    for(int i=0;i<n;i++)
    {
        cin>>tip>>visina;
        try
        {
            if(tip==1)
            {
                cin>>radius;
                tela[i]=new Cilindar(visina,radius);
            }

            else if(tip==2)
            {
                cin>>radius;
                tela[i]=new Konus(visina,radius);
            }

            else if(tip==3)
            {
                cin>>a>>b;
                tela[i]=new Kvadar(visina,a,b);
            }
        }
        catch(NegativnaVrednost & n)
        {
            n.message();
        }
    }

    teloSoNajgolemVolumen(tela,n);
    cout<<brtelasoosnovakrug(tela,n);
}
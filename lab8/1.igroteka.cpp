#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Forma{
protected:
    string boja;
    int gustina;

public:
    Forma(string boja=" ", int gustina=2)
    {
        this->boja=boja;
        this->gustina=gustina;
    }
};

class Igrachka
{
public:
    virtual float getVolumen() = 0;
    virtual float getMasa() = 0;
    virtual float getPlostina() = 0;
    virtual void pecati()=0;
};

class Topka :public Forma, public Igrachka
{
    int radius;
public:
    Topka(string boja=" ", int gustina=2,int radius=5) : Forma(boja,gustina)
    {
        this->radius=radius;
    }

    virtual float getVolumen()
    {
        return (4/3.0)*3.14*radius*radius*radius;
    }

    virtual float getMasa()
    {
        return gustina*getVolumen();
    }

    virtual float getPlostina()
    {
        return radius*radius*3.14*4;
    }

    virtual void pecati()
    {
        cout<<"Topka vo boja: "<<boja<<",gustina: "<<gustina<<",radius: "<<radius<<endl;
        cout<<"Volumen: "<<getVolumen()<<" Masa: "<<getMasa()<<" Ploshtina: "<<getPlostina()<<endl;
    }

};

class Kocka:public Forma, public Igrachka
{
    int visina;
    int shirina;
    int dlabochina;
public:
    Kocka(string boja=" ", int gustina=2,int visina=5,int shirina=4,int dlabochina=3) : Forma(boja,gustina)
    {
        this->visina=visina;
        this->shirina=shirina;
        this->dlabochina=dlabochina;
    }

    virtual float getVolumen()
    {
        return visina*shirina*dlabochina;
    }

    virtual float getMasa()
    {
        return gustina*getVolumen();
    }

    virtual float getPlostina()
    {
        return visina*shirina*6;
    }

    virtual void pecati()
    {
        cout<<"Kocka vo boja: "<<boja<<",gustina: "<<gustina<<",visina-shirina-dlabochina: "<<visina<<" "<<shirina<<" "<<dlabochina<<endl;
        cout<<"Volumen: "<<getVolumen()<<" Masa: "<<getMasa()<<" Ploshtina: "<<getPlostina()<<endl;
    }


};

int main()
{
    int n;
    cin>>n;
    Igrachka ** kupche=new Igrachka * [n];
    string boja;
    int gustina;
    int radius;
    int visina;
    int shirina;
    int dlabochina;
    int tip;


    for(int i=0;i<n;i++)
    {
        cin>>tip>>boja>>gustina;
        if(tip==1)                //11.46
        {
            cin>>radius;
            kupche[i]=new Topka(boja,gustina,radius);
        }
        else if(tip==2)          //60
        {
            cin>>visina>>shirina>>dlabochina;
            kupche[i]=new Kocka(boja,gustina,visina,shirina,dlabochina);
        }
    }

    for(int i=0;i<n;i++)
    {
        kupche[i]->pecati();
    }

    cout<<endl;

    Kocka Petra;
    cin>>boja>>gustina>>visina>>shirina>>dlabochina;
    Petra=Kocka(boja,gustina,visina,shirina,dlabochina); //120
    Petra.pecati();

    float vkupno=0;
    float max=0;
    for(int i=0;i<n;i++)
    {
        vkupno+=kupche[i]->getMasa();
        if(kupche[i]->getVolumen()>max)
            max=kupche[i]->getVolumen();
    }

    if(vkupno>Petra.getMasa())
        cout<<"DA"<<endl;
    else
        cout<<"NE"<<endl;

    cout<<abs(max-Petra.getVolumen())<<endl;
    return 0;
}
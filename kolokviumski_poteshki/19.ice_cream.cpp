#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class IceCream
{
    char *ime;
    char sostav[10];
    float cena;
    int popust;

public:
    IceCream(const char *ime=" ",const char *sostav=" ", float cena=0) //
    {
        this->ime=new char[strlen(ime)+1];
        strcpy(this->ime,ime);
        strcpy(this->sostav,sostav);
        this->cena=cena;
        popust=0; //
    }

    IceCream(const IceCream &other)
    {
        ime=new char[strlen(other.ime)+1];
        strcpy(ime,other.ime);
        strcpy(sostav,other.sostav);
        cena=other.cena;
        popust=other.popust; //
    }

    IceCream & operator = (const IceCream &other)
    {
        if(this!=&other)
        {
            delete [] ime;
            ime=new char[strlen(other.ime)+1];
            strcpy(ime,other.ime);
            strcpy(sostav,other.sostav);
            cena=other.cena;
        }
        return *this;
    }

    void setDiscount(int discount)
    {
        popust=discount;
    }

    void setName(char* name)
    {
        delete [] ime;
        ime=new char[strlen(name)+1];
        strcpy(ime,name);
    }

    void setName(const char* name)
    {
        delete [] ime;
        ime=new char[strlen(name)+1];
        strcpy(ime,name);
    }

    IceCream operator + (const IceCream &other) //zapishi i vidi posle
    {
        char *novo_ime=new char[strlen(ime)+1 + strlen(other.ime)+1];
        strcat(novo_ime,ime);
        strcat(novo_ime,"+");
        strcat(novo_ime,other.ime);
        cena+=10;

        IceCream res=IceCream(novo_ime,sostav,cena);
        res.setDiscount(popust);
        return res;
    }

    IceCream & operator ++ ()
    {
        popust+=5;
        return *this;
    }

    friend istream & operator >> (istream & in, IceCream & iceCream)
    {
        in>>iceCream.ime>>iceCream.sostav>>iceCream.cena>>iceCream.popust;
        return in;
    }

    friend ostream & operator << (ostream & out,const IceCream &iceCream)
    {
        out<<iceCream.ime<<":"<<iceCream.sostav<<" ";
        if(iceCream.popust>0)
            out<<iceCream.cena-(iceCream.cena*iceCream.popust/100)<<endl;
        else
            out<<iceCream.cena<< endl; //vidi posle nish bitno
        return out;
    }

    ~IceCream()
    {
        delete [] ime;
    }
};

class IceCreamShop
{
    char ime[50];
    IceCream *sladoledi;
    int broj_sladoledi;
public:
    /*IceCreamShop()
    {
        char *ime="Jagodica";
        broj_sladoledi=0;

    }*/ //
    IceCreamShop(char *ime)
    {
        strcpy(this->ime,ime);
        broj_sladoledi=0;
        this->sladoledi=new IceCream[broj_sladoledi];
    }

    IceCreamShop(IceCreamShop & other)
    {
        strcpy(ime,other.ime);
        broj_sladoledi=other.broj_sladoledi;
        sladoledi=new IceCream[other.broj_sladoledi];
        for(int i=0;i<broj_sladoledi;i++)
        {
            sladoledi[i]=other.sladoledi[i];
        }
    }

    IceCreamShop & operator = (const IceCreamShop & other)
    {
        if(this!=&other)
        {
            delete [] sladoledi;
            strcpy(ime,other.ime);
            broj_sladoledi=other.broj_sladoledi;
            sladoledi=new IceCream[other.broj_sladoledi];
            for(int i=0;i<broj_sladoledi;i++)
            {
                sladoledi[i]=other.sladoledi[i];
            }
        }
        return *this;
    }

    ~IceCreamShop()
    {
        delete [] sladoledi;
    }

    IceCreamShop & operator += (IceCream & iceCream)
    {
        IceCream *temp=new IceCream[broj_sladoledi+1];
        for(int i=0;i<broj_sladoledi;i++)
            temp[i]=sladoledi[i];

        temp[broj_sladoledi]=iceCream; ///******************temp ne sladoledi[]
        broj_sladoledi++;

        delete [] sladoledi;
        sladoledi=temp;

        return *this;
    }

    /*IceCreamShop& operator+= (IceCream &ic) { //vrati tvoe posle
        IceCream *tmp = sladoledi;
        sladoledi = new IceCream[broj_sladoledi + 1];
        for (int i = 0; i < broj_sladoledi; ++i) {
            sladoledi[i] = tmp[i];
        }

        delete [] tmp;
        sladoledi[broj_sladoledi] = ic;
        broj_sladoledi++;

        return *this;
    }*/

    friend ostream & operator << (ostream & out,const IceCreamShop &iceCreamShop)
    {
        out<<iceCreamShop.ime<<endl;
        for(int i=0;i<iceCreamShop.broj_sladoledi;i++)
            out<<iceCreamShop.sladoledi[i];
        return out;
    }
};
int main()
{
    /*IceCream c("J","jagoda", 50);
    IceCream c2;
    cin>>c2;
    //IceCream c2("C","chokolado",60);
    cout<<c2;

    IceCreamShop icsh("Pred Finki");
    cout<<icsh;
    icsh+=c;
    icsh+=c2;
    cout<<icsh;
    return 0;*/
    char name[100];
    char ingr[100];
    float price;
    int discount;

    int testCase;

    cin >> testCase;
    cin.get();
    if(testCase == 1) {
        cout << "====== TESTING IceCream CLASS ======" << endl;
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cin >> discount;
        cout << "CONSTRUCTOR" << endl;
        IceCream ic1(name, ingr, price);
        ic1.setDiscount(discount);
        cin.get();
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cin >> discount;
        IceCream ic2(name, ingr, price);
        ic2.setDiscount(discount);
        cout << "OPERATOR <<" << endl;
        cout << ic1 << endl;
        cout << ic2 << endl;
        cout << "OPERATOR ++" << endl;
        ++ic1;
        cout << ic1 << endl;
        cout << "OPERATOR +" << endl;
        IceCream ic3 = ic2 + "chocolate";
        cout << ic3 << endl;
    } else if(testCase == 2) {
        cout << "====== TESTING IceCream CONSTRUCTORS ======" << endl;
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cout << "CONSTRUCTOR" << endl;
        IceCream ic1(name, ingr, price);
        cout << ic1 << endl;
        cout << "COPY CONSTRUCTOR" << endl;
        IceCream ic2(ic1);
        cin.get();
        cin.getline(name,100);
        ic2.setName(name);
        cout << ic1 << endl;
        cout << ic2 << endl;
        cout << "OPERATOR =" << endl;
        ic1 = ic2;
        cin.getline(name,100);
        ic2.setName(name);
        cout << ic1 << endl;
        cout << ic2 << endl;

        cin >> discount;
        ic1.setDiscount(discount);


    } else if(testCase == 3) {
        cout << "====== TESTING IceCreamShop ======" << endl;
        char icsName[50];
        cin.getline(icsName,100);
        cout << "CONSTRUCTOR" << endl;
        IceCreamShop ics(icsName);
        int n;
        cin >> n;
        cout << "OPERATOR +=" << endl;
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,100);
            cin.getline(ingr,100);
            cin >> price;
            IceCream ic(name, ingr, price);
            ics += ic;
        }
        cout << ics;
    } else if(testCase == 4) {
        cout << "====== TESTING IceCreamShop CONSTRUCTORS ======" << endl;
        char icsName[50];
        cin.getline(icsName,100);
        IceCreamShop ics(icsName);
        int n;
        cin >> n;
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,100);
            cin.getline(ingr,100);
            cin >> price;
            IceCream ic(name, ingr, price);
            ics += ic;
        }
        IceCream x("FINKI fruits", "strawberry ice cream, raspberry ice cream, blueberry ice cream", 60);
        IceCreamShop icp = ics;
        ics+=x;
        cout << ics << endl;
        cout << icp << endl;
    }


    return 0;
}

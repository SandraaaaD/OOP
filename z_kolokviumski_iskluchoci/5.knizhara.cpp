#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;
int MAX=500;

enum typeC{standarden,lojalen,vip};
const char * tips[]{"standard","loyal","vip"};

class UserExistsException
{
public:
    void message()
    {
        cout<<"The user already exists in the list!"<<endl;
    }
};

class Customer
{
protected:
    string ime;
    string el_adresa;
    typeC tip;
    static int osnoven_popust;
    int dopolnitelen_popust=20;
    int br_kupeni_proizvodi;
public:
    Customer (string ime=" ", string el_adresa=" ", typeC tip=vip, int br_kupeni_proizvodi=0)
    {
        this->ime=ime;
        this->el_adresa=el_adresa;
        this->tip=tip;
        this->br_kupeni_proizvodi=br_kupeni_proizvodi;
    }

    static void setDiscount1(int p)
    {
        osnoven_popust=p;
    }

    friend ostream & operator << (ostream & out,Customer  c)
    {
        out<<c.ime<<endl;
        out<<c.el_adresa<<endl;
        out<<c.br_kupeni_proizvodi<<endl;
        out<<tips[c.tip]<<" ";
        if(c.tip==0)
        {
            out<<0;
        }
        else if(c.tip==1)
        {
            out<<osnoven_popust;
        }
        else if(c.tip==2)
        {
            out<<osnoven_popust+c.dopolnitelen_popust;
        }
        out<<endl;
        return out;
    }

    typeC getTip()
    {
        return tip;
    };

    void setTip(typeC t)
    {
        tip=t;
    };


    int getBrKupeniProizvodi()
    {
        return br_kupeni_proizvodi;
    }

    string &getEl_adresa()
    {
        return el_adresa;
    }
};

int Customer ::osnoven_popust=10;




class FINKI_bookstore
{
    Customer  * kupuvachi;
    int br_kupuvachi;
public:
    FINKI_bookstore()
    {
        br_kupuvachi=0;
        this->kupuvachi=new Customer [br_kupuvachi]; //paziiiiiiiiii!!!!!!!!!!!!!!!!!!!!!!

    }

    void update() //probaj opshta
    {
        for(int i=0;i<br_kupuvachi;i++)
        {
            if(kupuvachi[i].getTip()==0 && kupuvachi[i].getBrKupeniProizvodi()>5)
                kupuvachi[i].setTip(typeC(kupuvachi[i].getTip()+1));  //mozhi i samo typeC(1) ama vaka e poopshta za da unapedish klasa
            else if(kupuvachi[i].getTip()==1 && kupuvachi[i].getBrKupeniProizvodi()>10)
                kupuvachi[i].setTip(typeC(kupuvachi[i].getTip()+1));
        }
    }

    friend ostream & operator << (ostream & out,FINKI_bookstore &fb)
    {
        for(int i=0;i<fb.br_kupuvachi;i++)
            out<<fb.kupuvachi[i];
        return out;
    }

    FINKI_bookstore & operator += (Customer & c)
    {
        for(int i=0;i<br_kupuvachi;i++)
        {
            if(kupuvachi[i].getEl_adresa()==c.getEl_adresa())
                throw UserExistsException();
        }

        Customer * temp=new Customer [this->br_kupuvachi+1];
        for(int i=0;i<br_kupuvachi;i++)
        {
            temp[i]=kupuvachi[i];
        }

        temp[br_kupuvachi]=c;
        br_kupuvachi++;

        delete [] kupuvachi;
        kupuvachi=temp;

        return *this;
    }



    void setCustomers(Customer * customers, int n)
    {
        this->kupuvachi=new Customer [n]; //mora za da mu odredime nova golemina na dinamichkata
        for(int i=0;i<n;i++)
            this->kupuvachi[i]=customers[i];
        this->br_kupuvachi=n;
    }


};

int main() {
    int testCase;
    cin >> testCase;

    char name[MAX];
    char email[MAX];
    int tC;
    int discount;
    int numProducts;


    if (testCase == 1) {
        cout << "===== Test Case - Customer Class ======" << endl;
        cin.get();
        cin.getline(name, MAX);
        cin.getline(email, MAX);
        cin >> tC;
        cin >> numProducts;
        cout << "===== CONSTRUCTOR ======" << endl;
        Customer c(name, email, (typeC) tC, numProducts);
        cout << c;

    }

    if (testCase == 2) {
        cout << "===== Test Case - Static Members ======" << endl;
        cin.get();
        cin.getline(name, MAX);
        cin.getline(email, MAX);
        cin >> tC;
        cin >> numProducts;
        cout << "===== CONSTRUCTOR ======" << endl;
        Customer c(name, email, (typeC) tC, numProducts);
        cout << c;

        c.setDiscount1(5);

        cout << c;
    }

    if (testCase == 3){
        cout << "===== Test Case - FINKI-bookstore ======" << endl;
        FINKI_bookstore fc;
        int n;
        cin >> n;
        Customer customers[MAX];
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,MAX);
            cin.getline(email,MAX);
            cin >> tC;
            cin >> numProducts;
            Customer c(name, email, (typeC) tC, numProducts);
            customers[i] = c;
        }

        fc.setCustomers(customers, n);

        cout << fc <<endl;
    }

    if (testCase == 4){
        cout << "===== Test Case - operator+= ======" << endl;
        FINKI_bookstore fc;
        int n;
        cin >> n;
        Customer customers[MAX];
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,MAX);
            cin.getline(email,MAX);
            cin >> tC;
            cin >> numProducts;
            Customer c(name, email, (typeC) tC, numProducts);
            customers[i] = c;
            try{
                fc+=c;
            }
            catch (UserExistsException & u)
            {
                u.message();
            }
        }

        fc.setCustomers(customers, n);
        cout << "OPERATOR +=" << endl;
        cin.get();
        cin.getline(name,MAX);
        cin.getline(email,MAX);
        cin >> tC;
        cin >> numProducts;
        Customer c(name, email, (typeC) tC, numProducts);
        try {
            fc+=c;
        }
        catch (UserExistsException & u)
        {
            u.message();
        }

        cout << fc;
    }

    if (testCase == 5){
        cout << "===== Test Case - operator+= (exception) ======" << endl;
        FINKI_bookstore fc;
        int n;
        cin >> n;
        Customer customers[MAX];
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,MAX);
            cin.getline(email,MAX);
            cin >> tC;
            cin >> numProducts;
            Customer c(name, email, (typeC) tC, numProducts);
            customers[i] = c;
        }

        fc.setCustomers(customers, n);
        cout << "OPERATOR +=" << endl;
        cin.get();
        cin.getline(name,MAX);
        cin.getline(email,MAX);
        cin >> tC;
        cin >> numProducts;
        Customer c(name, email, (typeC) tC, numProducts); //
        try{
            fc+=c;
        }

        catch (UserExistsException & u)
        {
            u.message();
        }
        cout << fc;
    }

    if (testCase == 6){
        cout << "===== Test Case - update method  ======" << endl << endl;
        FINKI_bookstore fc;
        int n;
        cin >> n;
        Customer customers[MAX];
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,MAX);
            cin.getline(email,MAX);
            cin >> tC;
            cin >> numProducts;
            Customer c(name, email, (typeC) tC, numProducts);
            customers[i] = c;
        }

        fc.setCustomers(customers, n);

        cout << "Update:" << endl;
        fc.update();
        cout << fc;
    }
    return 0;
}
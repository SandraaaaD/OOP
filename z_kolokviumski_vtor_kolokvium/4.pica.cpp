#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

enum Size{small,big,family};
const char *sizes[]={"small","big","family"}; //vidi posle

class Pizza
{
protected:
    char ime[20];
    char sostojki[100];
    double cena;
public:
    Pizza(char *ime="", char *sostojki="", double cena=0)
    {
        strcpy(this->ime,ime);
        strcpy(this->sostojki,sostojki);
        this->cena=cena;
    }

    virtual double price()=0;

    bool operator < (Pizza &other) //mora &
    {
        return price()<other.price();
    }

    friend ostream & operator << (ostream & out,Pizza & p)
    {
        out<<p.ime<<": "<<p.sostojki<<", ";
        return out;
    }
};

class FlatPizza :public Pizza
{
    Size golemina;
public:
    FlatPizza(char *ime="", char *sostojki="", double cena=0, Size golemina=small) : Pizza(ime, sostojki, cena)
    {
        this->golemina=golemina;
    }

    virtual double price()
    {
        if(golemina==Size(0)) //0
            return cena*1.10;
        else if(golemina==Size(1))//1
            return cena*1.20;
        else
            return cena*1.30;
    }

    friend ostream & operator << (ostream & out,FlatPizza & p) //vidi kako da ja prepokriesh
    {
        out<<p.ime<<": "<<p.sostojki<<", "<<sizes[p.golemina]<<" - "<<p.price()<<endl;
        return out;
    }
};

class FoldedPizza :public Pizza
{
    bool brashno;
public:
    FoldedPizza(char *ime="", char *sostojki="", double cena=0,bool brashno= true) : Pizza(ime, sostojki, cena)
    {
        this->brashno=brashno;
    }

    void setWhiteFlour(bool brashno)
    {
        this->brashno=brashno;
    }

    virtual double price()
    {
        if(brashno)
            return cena*1.10;
        else
            return cena*1.30;
    }

    friend ostream & operator << (ostream & out,FoldedPizza & p) //vidi kako da ja prepokriesh
    {
        out<<p.ime<<": "<<p.sostojki<<", ";
        if(p.brashno)
            out<<"wf";
        else
            out<<"nwf";
        out<<" - "<<p.price()<<endl;
        return out;
    }


};

void expensivePizza(Pizza ** pici,int n)
{
    int max_i=0;
    //double max_cena=pici[0]->prodazhna_cena(); //0
    for(int i=1;i<n;i++)
    {
        if(*pici[max_i]<*pici[i]) //!(*pici[i]<*pici[max_i]) //prov
        {
            max_i=i;
        }
    }
    FlatPizza * casted_flat=dynamic_cast<FlatPizza *>(pici[max_i]);
    FoldedPizza * casted_foldet=dynamic_cast<FoldedPizza *>(pici[max_i]);
    if(casted_flat)
        cout<<*casted_flat;
    else
    {
        cout<<*casted_foldet;
    }
}


int main() {
    int test_case;
    char name[20];
    char ingredients[100];
    float inPrice;
    Size size;
    bool whiteFlour;

    cin >> test_case;
    if (test_case == 1) {
        // Test Case FlatPizza - Constructor, operator <<, price
        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FlatPizza fp(name, ingredients, inPrice);
        cout << fp;
    } else if (test_case == 2) {
        // Test Case FlatPizza - Constructor, operator <<, price
        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        int s;
        cin>>s;
        FlatPizza fp(name, ingredients, inPrice, (Size)s);
        cout << fp;

    } else if (test_case == 3) {
        // Test Case FoldedPizza - Constructor, operator <<, price
        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FoldedPizza fp(name, ingredients, inPrice);
        cout << fp;
    } else if (test_case == 4) {
        // Test Case FoldedPizza - Constructor, operator <<, price
        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FoldedPizza fp(name, ingredients, inPrice);
        fp.setWhiteFlour(false);
        cout << fp;

    } else if (test_case == 5) {
        // Test Cast - operator <, price
        int s;

        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        cin>>s;
        FlatPizza *fp1 = new FlatPizza(name, ingredients, inPrice, (Size)s);
        cout << *fp1;

        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        cin>>s;
        FlatPizza *fp2 = new FlatPizza(name, ingredients, inPrice, (Size)s);
        cout << *fp2;

        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FoldedPizza *fp3 = new FoldedPizza(name, ingredients, inPrice);
        cout << *fp3;

        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FoldedPizza *fp4 = new FoldedPizza(name, ingredients, inPrice);
        fp4->setWhiteFlour(false);
        cout << *fp4;

        cout<<"Lower price: "<<endl;
        if(*fp1<*fp2)
            cout<<fp1->price()<<endl;
        else cout<<fp2->price()<<endl;

        if(*fp1<*fp3)
            cout<<fp1->price()<<endl;
        else cout<<fp3->price()<<endl;

        if(*fp4<*fp2)
            cout<<fp4->price()<<endl;
        else cout<<fp2->price()<<endl;

        if(*fp3<*fp4)
            cout<<fp3->price()<<endl;
        else cout<<fp4->price()<<endl;

    } else if (test_case == 6) {
        // Test Cast - expensivePizza
        int num_p;
        int pizza_type;

        cin >> num_p;
        Pizza **pi = new Pizza *[num_p];
        for (int j = 0; j < num_p; ++j) {

            cin >> pizza_type;
            if (pizza_type == 1) {
                cin.get();
                cin.getline(name,20);

                cin.getline(ingredients,100);
                cin >> inPrice;
                int s;
                cin>>s;
                FlatPizza *fp = new FlatPizza(name, ingredients, inPrice, (Size)s);
                cout << (*fp);
                pi[j] = fp;
            }
            if (pizza_type == 2) {

                cin.get();
                cin.getline(name,20);
                cin.getline(ingredients,100);
                cin >> inPrice;
                FoldedPizza *fp =
                        new FoldedPizza (name, ingredients, inPrice);
                if(j%2)
                    (*fp).setWhiteFlour(false);
                cout << (*fp);
                pi[j] = fp;

            }
        }

        cout << endl;
        cout << "The most expensive pizza:\n";
        expensivePizza(pi,num_p);


    }
    return 0;
}

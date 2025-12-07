#include <iostream>
#include <cmath>
using namespace std;

struct Transakcija
{
    int identifikaciski_broj;
    int platena_suma;
    int provizija;
    bool debitna_ili_kreditna; //           0-debitna      1-kreditna
};

void read(Transakcija * t)
{
    cin>>t->identifikaciski_broj>>t->platena_suma>>t->provizija>>t->debitna_ili_kreditna;
}

void print(Transakcija t)
{
    cout<<t.identifikaciski_broj<<" "<<t.platena_suma+t.provizija<<endl;
}

void pechatenje_kraj(Transakcija t[],int n)
{
    bool so_kartichka= false;
    for(int i=0;i<n;i++)
    {
        if(t[i].debitna_ili_kreditna==1)
        {
            so_kartichka= true;
            print(t[i]);
        }
    }
    if(!so_kartichka)
        cout<<"No credit card transaction";
}
int main()
{
    int n;
    cin>>n;
    Transakcija t[100];
    for(int i=0;i<n;i++)
        read(&t[i]);
    pechatenje_kraj(t,n);
    return 0;
}
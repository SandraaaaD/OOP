#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class List
{
    int *broevi;
    int broj_broevi;

public:
    List()
    {
        broj_broevi = 0;
        broevi=new int[broj_broevi];
        //broevi = nullptr; //ako vejke zema niza ne od nula
    }

    List(int *broevi,int broj_broevi)
    {
        this->broj_broevi=broj_broevi;
        this->broevi=new int[broj_broevi]; //this
        for(int i=0;i<broj_broevi;i++)
        {
            this->broevi[i]=broevi[i];
        }
    }

    List(const List &other)
    {
        broj_broevi=other.broj_broevi;
        broevi=new int[other.broj_broevi];
        for(int i=0;i<broj_broevi;i++)
        {
            broevi[i]=other.broevi[i];
        }
    }

    List & operator =(const List &other)
    {
        if(this!=&other)
        {
            delete [] broevi;
            broj_broevi=other.broj_broevi;
            broevi=new int[other.broj_broevi];
            for(int i=0;i<broj_broevi;i++)
            {
                broevi[i]=other.broevi[i];
            }
        }
        return *this;
    }

    ~List()
    {
        delete [] broevi;
    }

    int sum()
    {
        int suma=0;
        for(int i=0;i<broj_broevi;i++)
            suma+=broevi[i];
        return suma;
    }

    double average()
    {
        return float(sum())/broj_broevi;
    }

    void add_element(int n)
    {
        int *temp=new int[broj_broevi+1];
        for(int i=0;i<broj_broevi;i++)
        {
            temp[i]=broevi[i];
        }
        delete [] broevi;
        broevi=temp;

        broevi[broj_broevi]=n;
        broj_broevi++;
    }

    void pecati()
    {
        cout<<broj_broevi<<": ";
        for(int i=0;i<broj_broevi;i++)
            cout<<broevi[i]<<" ";
        if(broj_broevi!=0)
        {
            cout<<"sum: "<<sum()<<" "<<"average: "<<average();
        }
        cout<<endl;
    }

    friend class ListContainer;
};

class ListContainer
{
    List *listi;
    int broj_listi;
    int obidi_za_listi=0;
    int neuspeshni_obidi=0;

public:
    ListContainer()
    {
        broj_listi=0;
        this->listi=new List[broj_listi];
    }

    ListContainer(const ListContainer &other)
    {
        broj_listi=other.broj_listi;
        listi=new List[other.broj_listi];
        for(int i=0;i<broj_listi;i++)
            listi[i]=other.listi[i];
    }

    ListContainer & operator =(const ListContainer &other)
    {
        if(this!=&other)
        {
            delete [] listi;
            broj_listi=other.broj_listi;
            listi=new List[other.broj_listi];
            for(int i=0;i<broj_listi;i++)
                listi[i]=other.listi[i];
        }
        return *this;
    }

    ~ListContainer()
    {
        delete [] listi;
    }

    void addNewList(List l)
    {
        bool klavanje= false;
        for(int i=0;i<broj_listi;i++)
        {
            if(l.sum()==listi[i].sum())
            {
                klavanje= true;
                neuspeshni_obidi++;
                break;
            }
        }
        if(!klavanje)
        {
            List *temp=new List[broj_listi+1];
            for(int i=0;i<broj_listi;i++)
            {
                temp[i]=listi[i];
            }

            delete [] listi;
            listi=temp;

            listi[broj_listi]=l;
            broj_listi++;

            obidi_za_listi++;
        }
    }

    int sum()
    {
        int suma=0;
        for(int i=0;i<broj_listi;i++)
        {
            suma+=listi[i].sum();
        }
        return suma;
    }

    /*double average()
    {
        double avg=0;
        for(int i=0;i<broj_listi;i++)
            avg+=listi[i].average();
        avg/=broj_listi;
        return avg;
    }*/

    double average() {
        int avg = 0;
        for(int i = 0; i < broj_listi; i++) {
            avg += listi[i].broj_broevi;
        }
        return (double)sum() / avg;
    }


    void print()
    {
        if(broj_listi==0)
            cout<<"The list is empty"<<endl;
        else
        {
            for(int i=0;i<broj_listi;i++)
            {
                cout<<"List number: "<<i+1<<" List info: ";
                listi[i].pecati();
            }
            cout<<"Sum: "<<sum()<<" Average: "<<average()<<endl;
            cout<<"Successful attempts: "<<obidi_za_listi<<" Failed attempts: "<<neuspeshni_obidi<<endl;
        }

    }
};

int main()
{
    /*List l;
    int n1,n2;
    cin>>n1>>n2;
    l.pecati();
    l.add_element(n1);
    l.add_element(n2);
    l.pecati();
    return 0;*/

    ListContainer lc;
    int N;
    cin>>N;

    for (int i=0;i<N;i++) {
        int n;
        int niza[100];

        cin>>n;

        for (int j=0;j<n;j++){
            cin>>niza[j];

        }

        List l=List(niza,n);

        lc.addNewList(l);
    }


    int testCase;
    cin>>testCase;

    if (testCase==1) {
        cout<<"Test case for operator ="<<endl;
        ListContainer lc1;
        lc1.print();
        cout<<lc1.sum()<<" "<<lc.sum()<<endl;
        lc1=lc;
        lc1.print();
        cout<<lc1.sum()<<" "<<lc.sum()<<endl;
        lc1.sum();
        lc1.average();

    }
    else {
        lc.print();
    }
}
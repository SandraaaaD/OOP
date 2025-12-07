#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Array
{
    int *content;
    int size; //kolku ima vistinski
    int capacity; //kolku sobira

public:
    Array(int capacity=10)
    {
        this->capacity=capacity;
        size=0;
        content=new int[capacity]; //zgolemvanjeto
    }

    Array(const Array & other)
    {
        this->capacity=other.capacity;
        this->size=other.size;
        this->content=new int[this->capacity];
        for(int i=0;i<size;i++)
        {
            this->content[i]=other.content[i];
        }
    }


    Array & operator =(const Array &other)
    {
        if(this!=&other)
        {
            delete [] content;
            this->capacity=other.capacity;
            this->size=other.size;
            this->content=new int[this->capacity];
            for(int i=0;i<size;i++)
            {
                this->content[i]=other.content[i];
            }
        }
    }

    ~Array()
    {
        delete [] content;
    }

    friend ostream &operator<<(ostream &out, const Array &a)
    {
        out<<"Capacity: "<< a.capacity<<endl;
        out<<"Size: "<<a.size<<endl;
        for(int i=0;i<a.size;i++)
        {
            out<<a.content[i]<<" ";
        }
        out<<endl;
        return out;
    }


    /*Array & operator += (int number)
    {
        if(size<capacity)
        {
            content[size]=number;
            size++;
        }
        else
        {
            int *temp=new int[2*capacity];
            capacity*=2;
            for(int i=0;i<size;i++)
            {
                temp[i]=content[i];
            }
            delete content;
            content=temp;

            content[size]=number; //
            size++;               // za da ni se klaj i toj element kaj sho e preminot
        }
        return *this;
    }*/

    Array & operator += (int number)
    {
        if(!(size<capacity))
        {
            int *temp=new int[2*capacity];
            capacity*=2;
            for(int i=0;i<size;i++)
            {
                temp[i]=content[i];
            }
            delete content;
            content=temp;
        }

        content[size]=number;
        size++;

        return *this;
    }

};

int main()
{
    Array a;
    cout<<a;
    int number;
    for(int i=0;i<20;i++)
    {
        cin>>number;
        a+=number; //razgledaj nedosfateno
        cout<<a;
    }
    return 0;
}

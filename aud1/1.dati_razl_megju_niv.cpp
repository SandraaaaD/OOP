#include <iostream>
#include <cmath>
using namespace std;

typedef struct Date
{
    int day;
    int month;
    int year;
}Date;

void vnesvanje(Date * d)
{
    cin>>d->day>>d->month>>d->year;
}

void citanje(Date d)
{
    cout<<d.day<<"."<<d.month<<"."<<d.year;
}

int pogolem(Date d1,Date d2)
{
    if(d1.year>d2.year)
        return 1;
    else if(d1.year<d2.year)
        return -1;
    else
    {
        if(d1.month>d2.month)
            return 1;
        else if(d1.month<d2.month)
            return -1;
        else
        {
            if(d1.day>d2.day)
                return 1;
            else if(d1.day<d2.day)
                return -1;
            else
                return 0;
        }
    }
}

int razlika(Date d1,Date d2)
{
    int denovi=0;
    denovi+=abs(d1.year-d2.year)*365;
    denovi+= abs(d1.month-d2.month)*30;
    denovi+= abs(d1.day-d2.day);
    return denovi;
}

void smena(Date& d1,Date& d2)
{
    int rez=pogolem(d1,d2);
    Date temp;
    if(rez==-1)
    {
        temp=d1;
        d1=d2;
        d2=temp;
    }
}

int razlika2(Date d1,Date d2)
{
    smena(d1,d2);
    int denovi=0;
    denovi+=(d1.year-d2.year)*365;
    denovi+= (d1.month-d2.month)*30;
    denovi+= (d1.day-d2.day);
    return denovi;
}


int main()
{
    Date d1,d2;
    vnesvanje(&d1);
    vnesvanje(&d2);
    citanje(d1);
    cout<<endl;
    citanje(d2);
    cout<<endl;
    int rez=pogolem(d1,d2);
    if(rez==1)
    {
        citanje(d1);
        cout<<" e pogolem od ";
        citanje(d2);
    }

    else if(rez==-1)
    {
        citanje(d1);
        cout<<"e pomal od ";
        citanje(d2);
    }

    else
    {
        citanje(d1);
        cout<<" e ednakov so ";
        citanje(d2);
    }
    cout<<endl;
    cout<<razlika(d1,d2)<<endl;
    cout<<razlika2(d1,d2);
    return 0;
}

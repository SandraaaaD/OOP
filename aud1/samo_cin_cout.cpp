#include <iostream>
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

int main()
{
    Date d;
    vnesvanje(&d);
    citanje(d);
    return 0;
}

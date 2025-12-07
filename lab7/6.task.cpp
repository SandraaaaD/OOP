#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Task
{
protected:
    char id[5];
public:
    Task(char *id)
    {
        strcpy(this->id,id);
    }

    Task(const Task & other)
    {
        strcpy(this->id,other.id);
    }

    Task & operator = (const Task & other)
    {
        strcpy(this->id,other.id);
        return *this;
    }

    virtual int getOrder()=0;
    virtual void print()=0;
    virtual bool operator == (Task & t)
    {
       // return strcmp(id, t.id)==0 && getOrder()==t.getOrder();
        return strcmp(id, t.id)==0;
    }

    /*virtual bool sporedi(Task & t)
    {
        return strcmp(id, t.id)==0;
    }*/


};

class TimedTask :public Task
{
    int vreme;
public:
    TimedTask(char *id, int vreme) : Task(id)
    {
        this->vreme=vreme;
    }

    TimedTask(const TimedTask & other) : Task(other)
    {
        this->vreme=other.vreme;
    }

    TimedTask & operator = (const TimedTask & other){
        if (this != &other) {
            Task::operator=(other); // Call base class assignment operator
            this->vreme = other.vreme;
        }
        return *this;
    }





    virtual int getOrder()
    {
        return vreme;
    }

    virtual void print()
    {
        cout<<"TimedTask so id: "<<id<<" i vreme="<<vreme<<endl;
    }

    int getVreme() const {
        return vreme;
    }

    virtual bool operator == (TimedTask & t)
    {
        // return strcmp(id, t.id)==0 && getOrder()==t.getOrder();
        //return Task::operator==(t) && vreme==t.vreme;
        return (strcmp(id, t.id) == 0) && (vreme == t.vreme);
    }

    virtual bool sporedi(TimedTask & t)
    {
        return strcmp(id, t.id)==0 && vreme==t.vreme;
    }








};

class PriorityTask :public Task
{
    int priority;
public:
    PriorityTask(char *id, int priority) : Task(id)
    {
        this->priority=priority;
    }

    virtual int getOrder()
    {
        return priority;
    }

    virtual void print()
    {
        cout<<"PriorityTask so id: "<<id<<" i priority="<<priority<<endl;
    }
};

void scheduleTimedTasks (Task ** tasks, int n, int t) //povtorisija
{
    TimedTask **timedtaskoj=new TimedTask * [n];
    int k=0;
    for(int i=0;i<n;i++)
    {
        TimedTask * casted = dynamic_cast <TimedTask *>(tasks[i]);
        if(casted)
        {
            timedtaskoj[k]=casted;
            k++;
        }
    }

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n-1-i;j++)
        {
            if(timedtaskoj[j]->getVreme()>timedtaskoj[j+1]->getVreme())
                swap(timedtaskoj[j],timedtaskoj[j+1]);

        }
    }
    for(int i=0;i<n;i++)
    {
        if(timedtaskoj[i]->getVreme()>t)
        {
            timedtaskoj[i]->print();
        }
    }
}

int main()
{
    int n;
    cin>>n;
    Task ** tasks=new Task * [n];
    char id[5];
    int vreme;
    int priority;
    int tip;

    for(int i=0;i<n;i++)
    {
        cin>>tip>>id;
        if(tip==1)
        {
            cin>>vreme;
            tasks[i]=new TimedTask(id,vreme);
        }

        if(tip==2)
        {
            cin>>priority;
            tasks[i]=new PriorityTask(id,priority);
        }
    }

    for(int i=0;i<n;i++)
    {
        tasks[i]->print();
    }

    //cout<<tasks[0]==tasks[1];
    //cout << (*tasks[0] == *tasks[1]); //vidi ama morash so * da oznachvash ko ke zemash neshto konkkretno od **niza
    //cout << tasks[0]->sporedi(*tasks[1]);
    tasks[0]->print();
    int t;
    cin>>t;
    scheduleTimedTasks(tasks,n,t);
}
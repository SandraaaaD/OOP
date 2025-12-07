#include<iostream>
#include <cstring>
#include <cmath>
using namespace std;

class Employee
{
    char ime[100];
    char prezime[100];
    int plata;
public:
    Employee(char ime[]="Sandra",char preizme[]="Damcheva",int plata=50000)
    {
        strcpy(this->ime,ime);
        strcpy(this->prezime,preizme);
        this->plata=plata;
    }

    Employee(const Employee &other)
    {
        strcpy(this->ime,other.ime);
        strcpy(this->prezime,other.prezime);
        this->plata=other.plata;
    }

    void printEmployee()
    {
        cout<<ime<<endl;
        cout<<prezime<<endl;
        cout<<plata<<endl;
    }

    int get_plata()
    {
        return plata;
    }

    friend class TechCompany;
};

class TechCompany
{
    char ime[100];
    Employee vraboten[100];
    int br_vraboteni;
public:
    TechCompany()
    {
        strcpy(ime,"Taskforce");
        br_vraboteni=0;
    }

    TechCompany(char ime[])
    {
        strcpy(this->ime,ime);
    }


    /*TechCompany(char ime[],Employee vraboten[],int br_vraboteni)
    {
        strcpy(this->ime,ime);
        for(int i=0;i<br_vraboteni;i++)
        {
            this->vraboten[i]=vraboten[i];
        }
        this->br_vraboteni=br_vraboteni;
    }*/



    void print_kompanija()
    {
        cout<<ime<<endl;
        cout<<br_vraboteni<<endl;
    }

    double getAverageOfEmployeeSalary()
    {
        double suma=0;
        for(int i=0;i<br_vraboteni;i++)
        {
            suma+=vraboten[i].plata;
        }
        double prosek=suma/br_vraboteni;
        return prosek;
    }

    void setBrVraboteni(int brVraboteni) {
        br_vraboteni = brVraboteni;
    }

    void setName(char ime[])
    {
        strcpy(this->ime,ime);
    }



    const char *getName() const {
        return ime;
    }

    const Employee *getEmployee(int index) const {
        return vraboten;
    }


    int getNumEmployees() const {
        return br_vraboteni;
    }

    char * getName()
    {
        return ime;
    }



    void addEmployee(Employee nov_vraboten)
    {
        vraboten[br_vraboteni]=nov_vraboten;
        br_vraboteni++;
    }

    friend TechCompany printCompanyWithHighestStdSalary(TechCompany company[],int numCompanies);
};

TechCompany printCompanyWithHighestAverageSalary(TechCompany company[],int numCompanies)
{
    TechCompany max=company[0];
    double max_prosek=max.getAverageOfEmployeeSalary();
    for(int i=1;i<numCompanies;i++)
    {
        if(company[i].getAverageOfEmployeeSalary()>max_prosek)
        {
            max_prosek=company[i].getAverageOfEmployeeSalary();
            max=company[i];
        }
    }
    return max;
}

TechCompany printCompanyWithHighestStdSalary(TechCompany company[],int numCompanies)
{
    TechCompany min;
    float VAR,STD,var_pomoshno;
    for(int i=0;i<numCompanies;i++)
    {
        var_pomoshno=0;
        for(int j=0;j<company[i].br_vraboteni;j++)
        {
            var_pomoshno+=((company[i].vraboten[j].get_plata()));
        }
    }
    return min;
}

bool isSameCompany(TechCompany company1,TechCompany company2)
{
    return strcmp(company1.getName(),company2.getName());
}

int main()
{
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        char name[100];
        cin >> name;

        TechCompany company;
        TechCompany companies[100];

        int m;
        cin >> m;

        for (int j = 0; j < m; j++) {
            char name[100];
            char surname[100];
            int salary;

            cin >> name;

            cin >> surname;

            cin >> salary;

            Employee employee(name, surname, salary);

            //company.addEmployee(employee);
        }

        companies[i] = Company(name,);
    }

    TechCompany kraj;
    kraj=printCompanyWithHighestAverageSalary(companies,n)
}





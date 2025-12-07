#include<iostream>
#include <cstring>
#include <cmath>
using namespace std;

class Student
{
    char ime[100];
    int br_indeks;
    double prosek;
    static int TOTAL_STUDENTS;
    static float SUM_OF_AVERAGES;
public:
    Student()
    {
        strcpy(ime,"Sandra");
        br_indeks=231072;
        prosek=5.0;
    }

    Student(char ime[],float prosek)
    {
        strcpy(this->ime,ime);

        br_indeks=231001+TOTAL_STUDENTS;
        TOTAL_STUDENTS++;
        this->prosek=prosek;


        SUM_OF_AVERAGES+= prosek;//mozhi i so this
    }

    void print()
    {
        cout<<br_indeks<<" "<<ime<<" "<<prosek<<endl;
    }


    int get_studenti_broj()
    {
        return TOTAL_STUDENTS;
    }

    static double averageOfAllStudents()
    {
        return SUM_OF_AVERAGES/TOTAL_STUDENTS;
    }
};


int Student::TOTAL_STUDENTS = 0;
float Student::SUM_OF_AVERAGES=0.0;


/*
class Student
{
    char ime[100];
    double prosek;
    static int BR_INDEKS;
public:
    Student()
    {
        strcpy(ime,"Sandra");
        prosek=5.0;
    }

    Student(char ime[],float prosek)
    {
        strcpy(this->ime,ime);
        this->prosek=prosek;


    }

    static int getBrIndeks();

    void print()
    {
        cout<<BR_INDEKS++<<" "<<ime<<" "<<prosek<<endl;
    }

};

int Student::BR_INDEKS = 231001;

int Student::getBrIndeks() {
    return BR_INDEKS;
}

int main()
{
    Student stefan ("Stefan", 9.0);
    //cout << Student::averageOfAllStudents() << endl;

    Student petko ("Petko", 9.18);
    //cout << Student::averageOfAllStudents() << endl;

    Student riste ("Riste", 9.1);
    //cout << Student::averageOfAllStudents() << endl;

    Student trajce ("Trajce", 9.2);
    //cout << Student::averageOfAllStudents() << endl;

    Student ana ("Ana", 10.0);
    //cout << Student::averageOfAllStudents() << endl;

    stefan.print();
    petko.print();
    riste.print();
    trajce.print();
    ana.print();
    return 0;
}*/
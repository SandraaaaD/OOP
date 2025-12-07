#include <iostream>
#include <cmath>
using namespace std;

struct Course
{
    char ime[10];
    int kod;
    int br_studenti_slushateli=0;
};
struct Student
{
    char ime[10];
    int br_indeks;
    int br_kursevi;
    int indeks_kurs[10];
};

void read_course(Course * kurs)
{
    cin>>kurs->ime>>kurs->kod;
}

void print_course(Course kurs)
{
    //cout<<kurs.br_studenti_slushateli<<endl;
    cout<<"Najpoznat kurs e: "<<kurs.ime<<endl;
}

void read_student(Student * student)
{
    cin>>student->ime>>student->br_indeks>>student->br_kursevi;
    for(int i=0;i<student->br_kursevi;i++)
    {
        cin>>student->indeks_kurs[i];
    }
}

int get_most_popular_course(Course kurs[],int br_kursevi)
{
    int max_slushateli=0;
    int max_kod=kurs[0].kod;
    for(int i=0;i<br_kursevi;i++)
    {
        if(kurs[i].br_studenti_slushateli>max_slushateli)
        {
            max_slushateli=kurs[i].br_studenti_slushateli;
            max_kod=kurs[i].kod;
        }
    }
    return max_kod;
}
 /*
int get_most_popular_course(Student student[],int br_studenti)
{
    int niza_kursovi[100];
    for(int i=0;i<br_studenti;i++)
    {
        for(int j=0;j<student[i].br_kursevi;i++)
        {
            niza_kursovi[student[i].indeks_kurs[j]]++;
        }
    }
    return
}*/

int main()
{
    int br_studenti,br_kursevi;
    Course kurs[100];
    Student student[100];
    cin>>br_studenti>>br_kursevi;
    for(int i=0;i<br_kursevi;i++)
        read_course(&kurs[i]);

    for(int i=0;i<br_studenti;i++)
        read_student(&student[i]);

    //pochetok na presmetkite(funkcijata e samo del podolu)
    int kod;
    for(int i=0;i<br_kursevi;i++)
    {
        kod=kurs[i].kod;
        for(int j=0;j<br_studenti;j++)
        {
            for(int k=0;k<student[i].br_kursevi;k++)
            {
                if(student[j].indeks_kurs[k]==kod)
                    kurs[i].br_studenti_slushateli++;
            }
        }
    }

    /*for(int i=0;i<br_kursevi;i++)
        print_course(kurs[i]);*/


    int kod_najpoznat;
    kod_najpoznat=get_most_popular_course(kurs,br_kursevi);
    for(int i=0;i<br_kursevi;i++)
    {
        if(kurs[i].kod==kod_najpoznat)
            print_course(kurs[i]);
    }
    return 0;
}
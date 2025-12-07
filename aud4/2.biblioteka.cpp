#include<iostream>
#include <cstring>
#include <cmath>
using namespace std;


class LibraryMember
{
private:
    char ime[100];
    int id;
public:
    LibraryMember()
    {
        strcpy(this->ime,"Sandra");
        this->id=5;
    }

    LibraryMember(char ime[],int id)
    {
        strcpy(this->ime,ime);
        this->id=id;
    }

    LibraryMember(LibraryMember &other)
    {
        strcpy(this->ime,other.ime);
        id=other.id;
    }

    void set_ime(char ime[])
    {
        strcpy(this->ime,ime);
    }

    char* get_ime()
    {
        return ime;
    }

    void set_id(int id)
    {
        this->id=id;
    }

    int get_id()
    {
        return id;
    }

    void print_renter()
    {
        cout<<ime<<" "<<id<<endl;
    }
};
class Book
{
    char ime[100];
    char avtor[100];
    bool dostapnost;
    LibraryMember renter;
public:
    Book()
    {
        strcpy(ime,"Pinokio");
        strcpy(avtor,"Jas");
        dostapnost= false;
    }
    Book(char ime[],char avtor[],bool dostapnost)
    {
        strcpy(this->ime,ime);
        strcpy(this->avtor,avtor);
        this->dostapnost=dostapnost;
    }

    Book(const Book &other)
    {
        strcpy(this->ime,other.ime);
        strcpy(this->avtor,other.avtor);
        this->dostapnost=other.dostapnost;
    }

    char* get_ime()
    {
        return ime;
    }

    char* get_avtor()
    {
        return avtor;
    }

    void set_dostapnost(bool dostapnost)
    {
        this->dostapnost=dostapnost;
    }


    bool get_dostapnost()
    {
        return dostapnost;
    }

    void set_renter(LibraryMember &renter)
    {
        this->renter=renter;
    }

    void print_kniga()
    {
        cout<<ime<<" "<<avtor<<" "<<dostapnost<<" ";
        if(dostapnost== false)
            renter.print_renter();
        cout<<endl;
    }

    friend class Library;
};

class Library
{
    char ime[100];
    int broj_na_knigi;
    Book kniga[100];
public:
    Library()
    {
        strcpy(ime,"Braka Miladinovci");
        broj_na_knigi=0;
    }

    /*Library(char ime[],int broj_na_knigi,Book kniga[])
    {
        strcpy(this->ime,ime);
        this->broj_na_knigi=broj_na_knigi;
        for (int i = 0; i < broj_na_knigi; i++)
        {
            this->kniga[i]=kniga[i];
        }
    }*/
    Library(char ime[]) //vidi vo video
    {
        strcpy(this->ime,ime);
        broj_na_knigi=0;
    }


    Library(Library &other)
    {
        strcpy(this->ime,other.ime);
        this->broj_na_knigi=other.broj_na_knigi;
        for (int i = 0; i < broj_na_knigi; i++)
        {
            this->kniga[i]=other.kniga[i];
        }
    }

    void addBook(Book &k)
    {
        if(broj_na_knigi == 1000)
        {
            cout<<"Capacity full"<<endl;
        }
        else
        {
            kniga[broj_na_knigi]=k;
            broj_na_knigi++;
        }
    }

    void print()
    {
        cout<<ime<<" "<<broj_na_knigi<<endl;
        for(int i=0;i<broj_na_knigi;i++)
            kniga[i].print_kniga();
    }

    friend void checkOutBook(LibraryMember chlen,Library &biblioteka, char ime[],char avtor[]);

};



void checkOutBook(LibraryMember chlen,Library &biblioteka, char ime[],char avtor[])
{
    for(int i=0;i<biblioteka.broj_na_knigi;i++)
    {
        if(strcmp(biblioteka.kniga[i].get_ime(),ime)==0 && strcmp(biblioteka.kniga[i].get_avtor(),avtor)==0)
        {
            if(biblioteka.kniga[i].get_dostapnost()== true)
            {
                biblioteka.kniga[i].set_dostapnost(false);
                biblioteka.kniga[i].set_renter(chlen);
            }
        }
    }
}

int main()
{
    Book b("Angels and demons", "Dan Brown", true);
    Book b1("DaVinci Code", "Dan Brown", true);
    Book b2("Lost symbol", "Dan Brown", true);
    Book b3("Inferno", "Dan Brown", true);

    Library library("Stefan's library");

    LibraryMember member; //id = 0, name = Stefan default constructor

    library.addBook(b);
    library.addBook(b1);
    library.addBook(b2);
    library.addBook(b3);

    library.print();
    cout<<endl;

    checkOutBook(member, library, "Lost symbol", "Dan Brown");

    library.print();
    return 0;
}
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <string>
#include <fstream>
using namespace std;




class Book
{
    string ime_kniga;
    string avtor;
    int godina_izdavanje;

public:
    Book(string ime_kniga="", string avtor="", int godina_izdavanje=0)
    {
        this->ime_kniga=ime_kniga;
        this->avtor=avtor;
        this->godina_izdavanje=godina_izdavanje;
    }

    bool operator == (Book & other) //
    {
        return this->ime_kniga==other.ime_kniga && this->avtor==other.avtor && this->godina_izdavanje==other.godina_izdavanje;
    }

    friend ostream & operator << (ostream & out,Book & b)
    {
        return out<<b.ime_kniga<<" "<<b.avtor<<" "<<b.godina_izdavanje<<endl;
    }

    string getAvtor()
    {
        return avtor;
    }
};

class BookAlreadyExists  //////vidi kako so info
{
    Book b;
public:
    BookAlreadyExists(const Book &b)
    {
        this->b=b;
    }


    void message() //vidi
    {
        cout<<"Book \""<<b<<"\"already exists in the library"<<endl;
    }
};


class Library
{
    string ime_biblio;
    int br_knigi;
    Book * knigi;

public:
    Library(string ime_biblio="")
    {
        this->ime_biblio=ime_biblio;
        br_knigi=0;
        this->knigi=new Book[br_knigi];
    }

    Library & operator +=(Book & b)
    {
        for(int i=0;i<br_knigi;i++)
        {
            if(knigi[i]==b) //vidi dali * ili & ili nesh dr
            {
                throw BookAlreadyExists(b); ///// ili books[i]
            }
        }

        Book * temp=new Book [br_knigi+1];
        for(int i=0;i<br_knigi;i++)
        {
            temp[i]=knigi[i];
        }

        temp[br_knigi]=b;
        br_knigi++;

        delete [] knigi;
        knigi=temp;

        return  *this;
    }

    friend ostream & operator << (ostream & out,Library & l)
    {
        out<<l.ime_biblio<<endl;
        for(int i=0;i<l.br_knigi;i++)
        {
            out<<l.knigi[i];
        }

        return out;
    }


    Book * getBooksByAuthor(string & author,int & numberFound)
    {
        Book * nova;
        int j=0;
        for(int i=0;i<br_knigi;i++)
        {
            if(knigi[i].getAvtor()==author)
            {
                nova[j]=knigi[i];
                j++;
            }
        }

        numberFound=j; //vidi dali raboti

        if(j==0)
            return nullptr;
        else
            return nova;
    }

};

void wtf() {
    ofstream fout("input.txt");

    string fname, lname;
    int points;
    string line;

    while (getline(std::cin, line)) {
        if (line == "----") {
            break;
        }
        fout << line << endl;
    }
}

void rff1() {
    ifstream fin("output1.txt");
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
}

void rff2() {
    ifstream fin("output2.txt");
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
}


int main()
{


    wtf(); //ja kreira datotekata input.txt


    //YOUR CODE STARTS HERE

    ifstream ifs("input.txt");

    string ime_kniga;
    string avtor;
    int godina_izdavanje;

    Library library;

    string ime_biblio;
    int n;
    Book * knigi; //ako treba vo konstruktoro da mu dam cela niza napraena
    Book kniga; //ako treba so += da dodavam

    getline(ifs,ime_biblio);
    library=Library(ime_biblio);

    ifs>>n;
    ifs.ignore();

    for(int i=0;i<n;i++)
    {
        getline(ifs,ime_kniga);
        getline(ifs,avtor);
        ifs>>godina_izdavanje;
        ifs.ignore();

        //cout<<ime_kniga<<" "<<avtor<<" "<<godina_izdavanje<<endl;
        kniga=Book(ime_kniga,avtor,godina_izdavanje);
        try{
            library+=kniga;
        }
        catch (BookAlreadyExists & b)
        {
            b.message();
        }

    }

    ifs.close();

    ofstream ofs1("output.txt");
    ofs1 << library;
    ofs1.close();


    //DO NOT MODIFY THE NEXT PART

    string author;
    getline(std::cin, author);

    //DO NOT MODIFY THE PART ABOVE, CONTINUE AFTER THIS COMMENT
    //TODO PRINT BOOKS WRITTEN BY AUTHOR IN FILE output2.txt
    ofstream ofs2("output2.txt");
    Book * nova=library.getBooksByAuthor(author,n);

    if(nova == nullptr)
        ofs2<<"None";
    else
    {
        for(int i=0;i<n;i++)
            ofs2<<nova[i];
    }

    ofs2.close();



    //YOUR CODE ENDS HERE
    rff1();
    cout << "Books written by " << author << " are: " << endl;
    rff2();

    return 0;
}





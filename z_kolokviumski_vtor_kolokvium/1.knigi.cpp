#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Book
{
protected:
    char ISBN[20];
    char naslov[50];
    char avtor[30];
    double cena;
public:
    Book(char *ISBN="", char *naslov="", char *avtor="", double cena=0)
    {
        strcpy(this->ISBN,ISBN);
        strcpy(this->naslov,naslov);
        strcpy(this->avtor,avtor);
        this->cena=cena;
    }

    Book(const Book & other)
    {
        strcpy(this->ISBN,other.ISBN);
        strcpy(this->naslov,other.naslov);
        strcpy(this->avtor,other.avtor);
        this->cena=other.cena;
    }

    Book & operator = (const Book & other) //netreba
    {
        if(this!=&other)
        {
            strcpy(this->ISBN,other.ISBN);
            strcpy(this->naslov,other.naslov);
            strcpy(this->avtor,other.avtor);
            this->cena=other.cena;
        }
        return *this;
    }

    virtual ~Book() //novo
    {

    }

    virtual double bookPrice()=0;

    bool operator > (Book &b)
    {
        return bookPrice()>b.bookPrice();
    }

    friend ostream & operator << (ostream & out,Book &b) //ne fajka bez &b oti
    {
        out<<b.ISBN<<": ";
        out<<b.naslov<<", ";
        out<<b.avtor<<" ";
        out<<b.bookPrice()<<endl;
        return out;
    }

    void setISBN(char *ISBN)
    {
        strcpy(this->ISBN,ISBN);
    }


};

class OnlineBook :public Book
{
    char *url;
    int golemina_mb;
public:
    OnlineBook(char *isbn="", char *naslov="", char *avtor="", double cena=0, char *url="", int golemina_mb=0) : Book(isbn, naslov, avtor, cena)
    {
        this->url=new char [strlen(url)+1];
        strcpy(this->url,url);
        this->golemina_mb=golemina_mb;
    }

    OnlineBook(const OnlineBook & other) : Book(other)
    {
        this->url=new char [strlen(other.url)+1];
        strcpy(this->url,other.url);
        this->golemina_mb=other.golemina_mb;
    }

    OnlineBook & operator = (const OnlineBook & other)
    {
        if(this!=&other)
        {
            delete [] url;
            strcpy(this->ISBN,other.ISBN);
            strcpy(this->naslov,other.naslov);
            strcpy(this->avtor,other.avtor);
            this->cena=other.cena;

            this->url=new char [strlen(other.url)+1];
            strcpy(this->url,other.url);
            this->golemina_mb=other.golemina_mb;
        }
        return *this;
    }

    ~OnlineBook()
    {
        delete [] url;
    }

    virtual double bookPrice()
    {
        if(golemina_mb>20)
            return cena*1.20;
        else
            return cena;
    }

};

class PrintBook :public Book
{
    double masa;
    bool zaliha;
public:
    PrintBook(char *isbn="", char *naslov="", char *avtor="", double cena=0, double masa=0, bool zaliha=0) : Book(isbn, naslov, avtor, cena)
    {
        this->masa=masa;
        this->zaliha=zaliha;
    }

    PrintBook(const PrintBook & other) : Book(other)
    {
        this->masa=other.masa;
        this->zaliha=other.zaliha;
    }

    PrintBook & operator = (const PrintBook & other)
    {
        if(this!=&other)
        {
            strcpy(this->ISBN,other.ISBN);
            strcpy(this->naslov,other.naslov);
            strcpy(this->avtor,other.avtor);
            this->cena=other.cena;

            this->masa=other.masa;
            this->zaliha=other.zaliha;
        }
        return *this;
    }

    virtual double bookPrice()
    {
        if(masa>0.7)
            return cena*1.15;
        else
            return cena;
    }

};

void mostExpensiveBook (Book** books, int n)
{
    int brojac_onlajn=0;
    int brojac_pecateni=0;
    for(int i=0;i<n;i++)
    {
        OnlineBook * casted_b=dynamic_cast<OnlineBook *>(books[i]); //mozhi so auto pazi brojkata books od i a ne od 0
        if(casted_b)
            brojac_onlajn++;
        else
            brojac_pecateni++;
    }
    cout<<"FINKI-Education"<<endl;
    cout<<"Total number of online books: "<<brojac_onlajn<<endl;
    cout<<"Total number of print books: "<<brojac_pecateni<<endl;

    /*Book *max=books[0];
    for(int i=1;i<n;i++)
    {
        if(*books[i]>*max)
        {
            *max=*books[i];
        }
    }
    cout<<"The most expensive book is: "<<endl;
    cout<<*max<<endl;
     */
    int max_i=0; //raboti so indeks oti pinaku nefajka vidi oti
    double max_cena=0;
    for(int i=1;i<n;i++)
    {
        if(*books[i]>*books[max_i])
        {
            max_i=i;
        }
    }
    cout<<"The most expensive book is: "<<endl;
    cout<<*books[max_i]<<endl;

}

int main(){

    char isbn[20], title[50], author[30], url[100];
    int size, tip;
    float price, weight;
    bool inStock;
    Book  **books;
    int n;


    cout << "====== Testing method mostExpensiveBook() ======" << endl;
    cin >> n;
    books = new Book *[n];

    for (int i = 0; i<n; i++){

        cin >> tip >> isbn;
        cin.get();
        cin.getline(title, 50);
        cin.getline(author, 30);
        cin >> price;
        if (tip == 1) {

            cin >> url;
            cin >> size;

            books[i] = new OnlineBook(isbn, title, author, price, url, size);

        }
        else {
            cin >> weight;
            cin >> inStock;

            books[i] = new PrintBook(isbn, title, author, price, weight, inStock);
        }
        cout<<*books[i]<<endl;
    }

    //mostExpensiveBook(books, n);


    for (int i = 0; i<n; i++) delete books[i];
    delete[] books;
    return 0;
}

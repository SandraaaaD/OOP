/*#include <iostream>
using namespace std;
int main()
{
    int godina;
    cout<<"Vnesi godina";
    cin>>godina;
    if((godina%4==0 && godina%10!=0)||(godina%400==0))
        cout<<"Godinata e prestapna";
    else
        cout<<"Godinata ne e prestapna";
    return 0;
}

#include <iostream>
using namespace std;

typedef struct Kompleksen_broj
{
    float realen_del;
    float imaginaren_del;
}Kompleksen_broj;

void read(Kompleksen_broj * k)
{
    cin>>k->realen_del>>k->imaginaren_del;
}


float operacija_real(Kompleksen_broj k1,Kompleksen_broj k2,char op)
{
    float real=0;
    if(op=='+')
    {
        real=k1.realen_del+k2.realen_del;
    }
    else if(op=='-')
    {
        real=k1.realen_del-k2.realen_del;
    }
    else if(op=='*')
    {
        real=k1.realen_del*k2.realen_del;
    }

    return real;
}

float operacija_img(Kompleksen_broj k1,Kompleksen_broj k2,char op)
{

    float img=0;
    if(op=='+')
    {
        img=k1.imaginaren_del+k2.imaginaren_del;
    }
    else if(op=='-')
    {
        img=k1.imaginaren_del-k2.imaginaren_del;
    }
    else if(op=='*')
    {
        img=k1.imaginaren_del*k2.imaginaren_del;
    }

    return img;
}

void print(Kompleksen_broj k1,Kompleksen_broj k2,char op)
{
    float realen_del=operacija_real(k1,k2,op);
    float imaginaren_del= operacija_img(k1,k2,op);
    if(imaginaren_del<0)
        cout<<realen_del<<imaginaren_del<<"i"<<endl;
    else if(imaginaren_del>0)
        cout<<realen_del<<"+"<<imaginaren_del<<"i"<<endl;
    else
        cout<<realen_del;
}


int main()
{
    Kompleksen_broj k1,k2;
    char op;
    read(&k1);
    cin>>op;
    read(&k2);
    print(k1,k2,op);
    return 0;
}
//
// Created by Stefan Andonov on 3/2/22.
//

#include<stdio.h>
#include<string.h>

struct Call {
    int day;
    int month;
    int year;
    char caller [10];
    char receiver [10];
    int duration;
};

typedef struct Call Call;

void readCall (Call * c) {
    scanf("%d/%d/%d %s %s %d", &c->day, &c->month, &c->year, c->caller, c->receiver, &c->duration);
}

void printCall (Call c) {
    printf("%02d/%02d/%d %s %s %d\n", c.day, c.month, c.year, c.caller, c.receiver, c.duration);
}

int main () {
    int N;
    scanf("%d", &N);

    Call calls [500];
    int totalDuration = 0;
    for (int i=0;i<N;i++) {
        readCall(calls + i);
        if (strcmp(calls[i].caller, "070214011")==0 && (calls[i].year==2019 || calls[i].year==2020)) {
            printCall(calls[i]);
            totalDuration+=calls[i].duration;
        }
    }
    printf("Total: %d sec.", totalDuration);

}



tochnaaaa
#include <iostream>
#include <cmath>
using namespace std;

struct Fakultet
{
    char ime[100];
    char skrateno_ime[10];
    int br_studenti;
};

struct Univerzitet
{
    char ime[10];
    int br_fakluteti; // dali treba?
    Fakultet fakultet[100];
    int vkupno_studenti=0;
};

void read_fakultet(Fakultet * fakultet)
{
    cin>>fakultet->ime>>fakultet->skrateno_ime>>fakultet->br_studenti;
}

void print_fakultet(Fakultet fakultet)
{
    cout<<fakultet.ime<<" "<<fakultet.skrateno_ime<<" "<<fakultet.br_studenti<<endl;
}

void read_univerzitet(Univerzitet * univerzitet)
{
    cin>>univerzitet->ime>>univerzitet->br_fakluteti;
    for(int i=0;i<univerzitet->br_fakluteti;i++)
        read_fakultet(&univerzitet->fakultet[i]);
}

void print_univerzitet(Univerzitet univerzitet)
{
    cout<<univerzitet.ime<<" "<<univerzitet.br_fakluteti<<endl;
    for(int i=0;i<univerzitet.br_fakluteti;i++)
        print_fakultet(univerzitet.fakultet[i]);
    cout<<endl;
}

void sortiranje_fakulteti(Univerzitet univerzitet[],int n)
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<univerzitet[i].br_fakluteti-1;j++)
        {
            if(univerzitet[i].fakultet[j].br_studenti<univerzitet[i].fakultet[j+1].br_studenti)
                swap(univerzitet[i].fakultet[j],univerzitet[i].fakultet[j+1]);
        }
    }
}





void sortiranje_univerziteti(Univerzitet univerzitet[],int n)
{
    //sortiranje_fakulteti(univerzitet,n); -mozhi i ovde i dolu seedno
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<univerzitet[i].br_fakluteti;j++)
            univerzitet[i].vkupno_studenti+=univerzitet[i].fakultet[j].br_studenti;
    }

    for(int i=0;i<n-1;i++) //najden probl (probaj so dodaenoto -i bez to)
    {
        if(univerzitet[i].vkupno_studenti<univerzitet[i+1].vkupno_studenti) //so < ne raboti why?
            swap(univerzitet[i],univerzitet[i+1]);
    }
}




int main()
{
    int n;
    cin>>n;
    Univerzitet univerzitet[100];
    for(int i=0;i<n;i++)
    {
        read_univerzitet(&univerzitet[i]);
    }

    sortiranje_fakulteti(univerzitet,n);
    sortiranje_univerziteti(univerzitet,n);

    for(int i=0;i<n;i++)
    {
        print_univerzitet(univerzitet[i]);
    }
    return 0;
}

#include<iostream>
#include <cstring>
using namespace std;

class Email {
private:
    char sender[40];
    char receiver[40];
    char subject[200];
    char body[3000];
public:
    //2in1 nescafe
    Email(char *_sender = "stefan.andonov@finki.ukim.mk",
          char *_receiver = "info@finki.ukim.mk",
          char *_subject = "NO SUBJECT",
          char *_body = "NO BODY") {
        strcpy(sender, _sender);
        strcpy(receiver, _receiver);
        strcpy(subject, _subject);
        strcpy(body, _body);
    }

    void display() {
        cout << "Sender:\t\t\t" << sender << endl;
        cout << "Receiver:\t\t" << receiver << endl;
        cout << "Subject:\t\t" << subject << endl;
        cout << "Message" << endl;
        cout << "----------------------------------------" << endl;
        cout << body << endl;
        cout << "----------------------------------------" << endl;
    }
};

bool validateEmail(char *email) {

    char *atEmail = strchr(email, '@');

    if (atEmail == nullptr) {
        return false;
    }

    char *firstDotPointer = strchr(atEmail, '.');

    return firstDotPointer != nullptr;

//    int atIdx = -1;
//    for (int i = 0; i < strlen(email); i++) {
//        if (email[i] == '@') {
//            atIdx = i;
//            break;
//        }
//    }
//
//    if (atIdx == -1) {
//        return false;
//    }
//
//    for (int i = atIdx + 1; i < strlen(email); i++) {
//        if (email[i]=='.'){
//            return true;
//        }
//    }
//
//    return false;
}

int main() {
    //5 ways to create an email using the above constructor
//    Email email;
//    Email email2 ("gjorgj@finki.ukim.mk");
//    Email email3 ("gjorgj@finki.ukim.mk", "ivan@finki.ukim.mk");
//    Email email4 ("gjorgj@finki.ukim.mk", "ivan@finki.ukim.mk", "subject nekojsi");
//    Email email5 ("gjorgj@finki.ukim.mk", "ivan@finki.ukim.mk", "subject", "ova e poraka so konstruktor so 4 argumenti");
//    email.display();
//    email2.display();
//    email3.display();
//    email4.display();
//    email5.display();

    char sender[40];
    char receiver[40];
    char subject[200];
    char body[3000];

    cin.getline(sender, 40);
    cin.getline(receiver, 40);
    cin.getline(subject, 200);
    cin.getline(body, 200);


    if (validateEmail(sender)) {
        if (validateEmail(receiver)) {
            Email email(sender, receiver, subject, body);
            email.display();
        } else {
            cout << receiver << " is not a valid email address" << endl;
        }
    } else {
        cout << sender << " is not a valid email address" << endl;
    }

    return 0;
}
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Datum
{
private:
    int den;
    int mesec;
    int godina;
public:
    Datum()
    {
        den=1;
        mesec=1;
        godina=2001;
    }

    Datum(int _den, int _mesec, int _godina)
    {
        den=_den;
        mesec=_mesec;
        godina=_godina;
    }

    Datum(Datum &other)
    {
        den=other.den;
        mesec=other.mesec;
        godina=other.godina;
    }

    void print_datum()
    {
        cout<<setw(2)<<setfill('0')<<den<<"."<<setw(2)<<setfill('0')<<mesec<<"."<<godina<<endl;
    }

    friend int sporedba_na_datumi(Datum d1,Datum d2);
};

int main()
{
    Datum d;
    Datum d1(5,5,2023);
    Datum d2(3, 3, 2033);
    Datum d3(d1);
    d.print_datum();
    d1.print_datum();
    d2.print_datum();
    d3.print_datum();
    return 0;
}

#include<iostream>
#include <cstring>
using namespace std;

class LibraryMember {
private:
    int id;
    char name[50];
public:
    LibraryMember(int id = 0, char *name = "Stefan") {
        this->id = id;
        strcpy(this->name, name);
    }

    friend class Book;
};

class Book {
private:
    char title[50];
    char author[50];
    bool isAvailable;
    LibraryMember rentedBy;
public:
    Book(char *title = "no name", char *author = "no author", bool isAvailable = true) {
        strcpy(this->title, title);
        strcpy(this->author, author);
        this->isAvailable = isAvailable;
    }

    Book(const Book &other) {
        strcpy(this->title, other.title);
        strcpy(this->author, other.author);
        this->isAvailable = other.isAvailable;
    }

    void print() {
        cout << title << " (" << author << ") " << (isAvailable ? "YES" : "NO") << " " << (!isAvailable ? rentedBy.name : "") <<  endl;
    }

    friend class Library;

    const char *getTitle() const {
        return title;
    }

    const char *getAuthor() const {
        return author;
    }

    bool getIsAvailable() const {
        return isAvailable;
    }

    const LibraryMember &getRentedBy() const {
        return rentedBy;
    }

    void setIsAvailable (bool isAvailable) {
        this->isAvailable = isAvailable;
    }

    void setRentedBy (LibraryMember & member){
        this->rentedBy = member;
    }
};

class Library {
private:
    char name[50];
    Book books[1000]; //1000 pati default constructor na Book
    int n;
public:
    Library(char *name = "Brakja Miladinovci") {
        strcpy(this->name, name);
        n = 0;
    }

    void addBook(Book &book) {
        if (n == 1000) {
            cout << "Capacity full" << endl;
        } else {
            books[n] = book;
            ++n;
        }
    }

    void print() {
        cout << name << endl;
        for (int i = 0; i < n; i++) {
            books[i].print();
        }
    }

    friend void checkOutBook(LibraryMember member, Library & library, char *title, char *author);
};


void checkOutBook(LibraryMember member, Library & library, char *title, char *author) {
    for (int i = 0; i < library.n; i++) {
        if (strcmp(library.books[i].getTitle(), title) == 0 && strcmp(library.books[i].getAuthor(), author) == 0 &&
            library.books[i].getIsAvailable()) {
            library.books[i].setRentedBy(member);
            library.books[i].setIsAvailable(false);
        }
    }
}

int main() {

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

    checkOutBook(member, library, "Lost symbol", "Dan Brown");

    library.print();
    return 0;
}

#include<iostream>
#include <cstring>
using namespace std;


class Voz
{
    char realcija[50];
    float br_km;
    int br_patnici;

public:
    Voz(char realcija[]="Bitola-Skopje",float br_km=50,int br_patnici=100)
    {
        strcpy(this->realcija,realcija);
        this->br_km=br_km;
        this->br_patnici=br_patnici;
    }

    Voz(const Voz & other)
    {
        strcpy(this->realcija,other.realcija);
        this->br_km=other.br_km;
        this->br_patnici=other.br_patnici;
    }

    void print_voz()
    {
        cout<<"Najkratka relacija: "<<realcija<<" ("<<br_km<<"km)";
    }

    int get_km()
    {
        return br_km;
    }
};

class ZeleznickaStanica
{
    char grad[50];
    Voz voz[100];
    int br_vozovi;
public:
    ZeleznickaStanica()
    {
        strcpy(grad,"Skopje");
        br_vozovi=0;
    }

    ZeleznickaStanica(char grad[],Voz voz[],int br_vozovi)
    {
        strcpy(this->grad,grad);
        for(int i=0;i<br_vozovi;i++)
        {
            this->voz[i]=voz[i];
        }
        this->br_vozovi=br_vozovi;
    }

    char * get_grad()
    {
        return grad;
    }

    int get_br_vozovi()
    {
        return br_vozovi;
    }

    friend void najkratkaRelacija(ZeleznickaStanica *zs, int n, char *grad);
};

void najkratkaRelacija(ZeleznickaStanica *zs, int n, char *grad)
{
    Voz tochen;
    int najmalku_km=10000;
    for(int i=0;i<n;i++)
    {
        if(strcmp(zs->get_grad(),grad)==0)
        {
            for(int j=0;j<zs->get_br_vozovi();j++)
            {
                if(zs[i].voz[j].get_km()<najmalku_km)
                {
                    tochen=zs[i].voz[j];
                    najmalku_km=zs[i].voz[j].get_km();
                }
            }
        }
    }
    tochen.print_voz();
}

int main(){

    int n;
    cin>>n; //se cita brojot na zelezlnichki stanici
    char grad_[50];
    Voz voz[100];
    int br_vozovi;
    char realcija[50];
    float br_km;
    int br_patnici;

    ZeleznickaStanica zStanica[100];
    for (int i=0;i<n;i++){
        //se citaat infomracii za n zelezlnichkite stanici i se zacuvuvaat vo poleto zStanica
        cin>>grad_>>br_vozovi;
        for(int j=0;j<br_vozovi;j++)
        {
            cin>>realcija>>br_km>>br_patnici;
            voz[j]=Voz(realcija,br_km,br_patnici);
        }
        zStanica[i]=ZeleznickaStanica(grad_,voz,br_vozovi);
    }

    char grad[25];
    cin>>grad;

    najkratkaRelacija(zStanica,n,grad);
    return 0;
}

#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Patnik
{
    char ime[100];
    int klasa;
    bool velosiped;

public:
    Patnik(char *ime="Sandra", int klasa=1, bool velosiped=0)
    {
        strcpy(this->ime,ime);
        this->klasa=klasa;
        this->velosiped=velosiped;
    }

    Patnik(const Patnik & other)
    {
        strcpy(this->ime,other.ime);
        this->klasa=other.klasa;
        this->velosiped=other.velosiped;
    }


    /*void print_patnik()
    {
        cout<<ime<<endl;
        cout<<klasa<<endl;
        cout<<velosiped<<endl;
    }
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class IceCream
{
    char *ime;
    char sostav[100];
    float cena;
    int popust;

public:
    IceCream(const char *ime=" ",const char *sostav=" ", float cena=0) //
    {
        this->ime=new char[strlen(ime)+1];
        strcpy(this->ime,ime);
        strcpy(this->sostav,sostav);
        this->cena=cena;
        popust=0; //
    }

    IceCream(const IceCream &other)
    {
        ime=new char[strlen(other.ime)+1];
        strcpy(ime,other.ime);
        strcpy(sostav,other.sostav);
        cena=other.cena;
        popust=other.popust; //
    }

    IceCream & operator = (const IceCream &other)
    {
        if(this!=&other)
        {
            delete [] ime;
            ime=new char[strlen(other.ime)+1];
            strcpy(ime,other.ime);
            strcpy(sostav,other.sostav);
            cena=other.cena;
            popust=other.popust;
        }
        return *this;
    }

    void setDiscount(int discount)
    {
        this->popust=discount;//Se stava this-> i vo set metodot
    }


    void setName(const char* name)
    {
        delete [] ime;
        ime=new char[strlen(name)+1];
        strcpy(this->ime,name);
    }

    IceCream operator + (const IceCream &other)
    {
        char *novo_ime=new char[strlen(ime)+1 + strlen(other.ime)+1];
        strcat(novo_ime,ime);
        strcat(novo_ime,"+");
        strcat(novo_ime,other.ime);

        IceCream res=IceCream(novo_ime,sostav,cena+10);
        res.setDiscount(popust);
        return res;
    }

    IceCream & operator ++ ()
    {
        popust+=5;
        return *this;
    }

    friend istream & operator >> (istream & in, IceCream & iceCream)
    {
        in>>iceCream.ime>>iceCream.sostav>>iceCream.cena>>iceCream.popust;
        return in;
    }

    friend ostream & operator << (ostream & out,const IceCream &iceCream)
    {
        out<<iceCream.ime<<": "<<iceCream.sostav<<" ";
        if(iceCream.popust>0)
            out<<iceCream.cena-(iceCream.cena*iceCream.popust/100)<<endl;
        else
            out<<iceCream.cena<< endl; //vidi posle nish bitno
        return out;
    }

    ~IceCream()
    {
        delete [] ime;
    }
};

class IceCreamShop
{
    char ime[50];
    IceCream *sladoledi;
    int broj_sladoledi;
public:
    IceCreamShop()
    {
        char *ime="Jagodica";
        broj_sladoledi=0;

    }//
    IceCreamShop( char *ime="")
    {
        strcpy(this->ime,ime);
        this->broj_sladoledi=0;
        this->sladoledi=new IceCream[broj_sladoledi];
    }

    IceCreamShop(const IceCreamShop & other)
    {
        strcpy(ime,other.ime);
        broj_sladoledi=other.broj_sladoledi;
        sladoledi=new IceCream[other.broj_sladoledi];
        for(int i=0;i<broj_sladoledi;i++)
        {
            sladoledi[i]=other.sladoledi[i];
        }
    }

    IceCreamShop & operator = (const IceCreamShop & other)
    {
        if(this!=&other)
        {
            delete [] sladoledi;
            strcpy(ime,other.ime);
            broj_sladoledi=other.broj_sladoledi;
            sladoledi=new IceCream[other.broj_sladoledi];
            for(int i=0;i<broj_sladoledi;i++)
            {
                sladoledi[i]=other.sladoledi[i];
            }
        }
        return *this;
    }

    ~IceCreamShop()
    {
        delete [] sladoledi;
    }

    IceCreamShop & operator += (IceCream & iceCream)
    {
        IceCream *temp=new IceCream[broj_sladoledi+1];
        for(int i=0;i<broj_sladoledi;i++){
            temp[i]=sladoledi[i];}

        temp[broj_sladoledi++]=iceCream;// Novio chlen se dodava vo temp

        delete [] sladoledi;
        sladoledi=temp;

        return *this;
    }

    IceCreamShop& operator+= (IceCream &ic) { //vrati tvoe posle
        IceCream *tmp = sladoledi;
        sladoledi = new IceCream[broj_sladoledi + 1];
        for (int i = 0; i < broj_sladoledi; ++i) {
            sladoledi[i] = tmp[i];
        }

        delete [] tmp;
        sladoledi[broj_sladoledi] = ic;
        broj_sladoledi++;

        return *this;
    }

    friend ostream & operator << (ostream & out,const IceCreamShop &iceCreamShop)
    {
        out<<iceCreamShop.ime<<endl;
        for(int i=0;i<iceCreamShop.broj_sladoledi;i++)
            out<<iceCreamShop.sladoledi[i];
        return out;
    }
};
int main() {
    char name[100];
    char ingr[100];
    float price;
    int discount;

    int testCase;

    cin >> testCase;
    cin.get();
    if(testCase == 1) {
        cout << "====== TESTING IceCream CLASS ======" << endl;
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cin >> discount;
        cout << "CONSTRUCTOR" << endl;
        IceCream ic1(name, ingr, price);
        ic1.setDiscount(discount);
        cin.get();
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cin >> discount;
        IceCream ic2(name, ingr, price);
        ic2.setDiscount(discount);
        cout << "OPERATOR <<" << endl;
        cout << ic1 << endl;
        cout << ic2 << endl;
        cout << "OPERATOR ++" << endl;
        ++ic1;
        cout << ic1 << endl;
        cout << "OPERATOR +" << endl;
        IceCream ic3 = ic2 + "chocolate";
        cout << ic3 << endl;
    } else if(testCase == 2) {
        cout << "====== TESTING IceCream CONSTRUCTORS ======" << endl;
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cout << "CONSTRUCTOR" << endl;
        IceCream ic1(name, ingr, price);
        cout << ic1 << endl;
        cout << "COPY CONSTRUCTOR" << endl;
        IceCream ic2(ic1);
        cin.get();
        cin.getline(name,100);
        ic2.setName(name);
        cout << ic1 << endl;
        cout << ic2 << endl;
        cout << "OPERATOR =" << endl;
        ic1 = ic2;
        cin.getline(name,100);
        ic2.setName(name);
        cout << ic1 << endl;
        cout << ic2 << endl;

        cin >> discount;
        ic1.setDiscount(discount);


    } else if(testCase == 3) {
        cout << "====== TESTING IceCreamShop ======" << endl;
        char icsName[50];
        cin.getline(icsName,100);
        cout << "CONSTRUCTOR" << endl;
        IceCreamShop ics(icsName);
        int n;
        cin >> n;
        cout << "OPERATOR +=" << endl;
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,100);
            cin.getline(ingr,100);
            cin >> price;
            IceCream ic(name, ingr, price);
            ics += ic;
        }
        cout << ics;
    } else if(testCase == 4) {
        cout << "====== TESTING IceCreamShop CONSTRUCTORS ======" << endl;
        char icsName[50];
        cin.getline(icsName,100);
        IceCreamShop ics(icsName);
        int n;
        cin >> n;
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,100);
            cin.getline(ingr,100);
            cin >> price;
            IceCream ic(name, ingr, price);
            ics += ic;
        }
        IceCream x("FINKI fruits", "strawberry ice cream, raspberry ice cream, blueberry ice cream", 60);
        IceCreamShop icp = ics;
        ics+=x;
        cout << ics << endl;
        cout << icp << endl;
    }


    return 0;
}

#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

enum Extension{
    txt,
    pdf,
    exe
};

int main()
{
    int br;
    cin>>br;
    cout<<Extension(1);
    return 0;
}*/

    /*if(tekst1==tekst2)
        cout<<"se";
    else
        cout<<"ne se";

    tekst1+=".";
    tekst1+=tekst2;
    cout<<tekst1;*/

    /*int first=tekst2.find("apple");
    int last=tekst2.rfind("apple");
    cout<<first<<endl;
    cout<<last<<endl;*/

    /*int  first=tekst2.find_last_not_of("e");
    cout<<tekst2.length()<<endl;
    cout<<first;*/
    /*string nov=("novo");

    tekst1.insert(6,nov,2,2);
    cout<<tekst1;*/

    /*string t3("22 Jas sum majmuni");
    cout<<t3<<endl;
    int broj= stoi(t3);
    cout<<broj;*/

    /*string str3 = "31477 with ";
    int strInt3 = stoi(str3);
    cout<<strInt3;*/

    /*int broj=2;
    string br= to_string(broj);
    tekst1+=br;
    cout<<tekst1;*/

    /*int najdi;
    najdi=tekst2.find_last_of("b");
    cout<<najdi;*/

    /*string smena="sme";

    string tekst="X X X X";
    cout<<tekst<<endl;
    for(int i=0;i<tekst.length();i++)
    {
        if(tekst.compare(i,1,"X")==0)
            tekst.replace(i,1,smena,1,2);
    }*/

    /*for(int i=0;i<tekst.length();i++)
    {
        if(tekst[i]=="X")
    }*/

    /*for (char &c : tekst) {
        if (c == 'X') {
            c = '50';
        }
    }*/

    /*int a=0;

    string str ("Please split this sentence into tokens");
    char cstr[100];
    strcpy (cstr, str.c_str());
    char * p = strtok (cstr," ");
    while (p!=0)
    {
        a++;
        cout << p <<endl;
        p = strtok(NULL," ");
    }
    cout<<a;
    return 0;

    int a=0;

    string str ("Please split this sentence into tokens");
    char cstr[100];
    strcpy (cstr, str.c_str());
    char * p = strtok (cstr," ");
    while (p!=0)
    {
        a++;
        cout << p <<endl;
        p = strtok(NULL," ");
    }
    cout<<a;
    return 0;
}

--------------------------- za 10 natprevari da sobira
*/

#include<iostream>
#include <iomanip>
#include <cstring>
#include <string>
#include <cmath>
/*
class Natprevar
{
    int niza[10];
    int brojac_el;
public:
    Natprevar()
    {
        brojac_el=0;
    }

    Natprevar & operator += (int n)
    {
        brojac_el++;
        if(brojac_el<10)
        {
            for(int i=brojac_el;i>0;i--) //ne =
            {
                niza[i]=niza[i-1];
            }
        }
        else
        {
            for(int i=9;i>0;i--) //ne =
            {
                niza[i]=niza[i-1];
            }
        }

        niza[0]=n;
        return *this;
    }

    void print()
    {
        cout<<"Broj na elementi: "<<brojac_el<<" Elementi: ";
        if(brojac_el<10)
        {
            for(int i=0;i<brojac_el;i++) //ne =
            {
                cout<<niza[i]<<" ";
            }
        }

        else
        {
            for(int i=0;i<10;i++) //ne =
            {
                cout<<niza[i]<<" ";
            }
        }
        cout<<endl;
    }
};

int main()
{
    Natprevar n;
    n+=1;
    n+=2;
    n+=3;
    n+=4;
    n+=5;
    n+=6;
    n+=7;
    n+=8;
    n+=9;
    n+=10;
    n+=11;
    n+=12;
    n.print();
}
-----------------------

int main()
{
    int osnovna_cena=5;
    int procent=300;
    char tekst[100];
    bool roaming;
    cin.getline(tekst,500);
    cin>>roaming;
    double x;
    int dolzhina_niza= strlen(tekst);
    cout<<dolzhina_niza<<endl;
    x=double(dolzhina_niza)/160;
    cout<<"x: "<<x<<endl;

    int sporedba_x=x;
    cout<<"spx: "<<sporedba_x<<endl;
    if(sporedba_x!=x)
        sporedba_x+=1;
    cout<<"spx+1: "<<sporedba_x<<endl;
    cout<<endl;
    double cena;
    if(roaming)
        cena=(osnovna_cena*sporedba_x + osnovna_cena*sporedba_x*(procent/100));
    else
        cena=(osnovna_cena*sporedba_x*1.18);
    cout<<cena;
}


int main()
{
    int suma=0;
    for(int i=1;i<=4;i++)
    {
        for(int j=1;j<=3;j++)
            suma+=i*j;
    }

    cout<<suma;
}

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
        Book * nova=new Book[br_knigi];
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
   /*Book *getBooksByAuthor(string &author, int &numberFound) { //negovata podobra

       numberFound=0;
       for (int i=0; i<br_knigi; i++) {
           if (knigi[i].getAvtor() == author) {
               numberFound++;
           }
       }

       Book *result = new Book[numberFound];
       int j = 0;
       for (int i = 0; i < br_knigi; i++) {
           if (knigi[i].getAvtor() == author) {
               result[j++] = knigi[i];
           }
       }

       if (numberFound == 0) {
           return nullptr;
       } else {
           return result;
       }
   }

};
int main()
{
    string ime_kniga;
    string avtor;
    int godina_izdavanje;

    Library library;

    string ime_biblio;
    int n;
    Book * knigi; //ako treba vo konstruktoro da mu dam cela niza napraena
    Book kniga; //ako treba so += da dodavam

    getline(cin,ime_biblio);
    //cout<<ime_biblio<<endl;
    library=Library(ime_biblio);

    cin>>n;
    cin.ignore();

    for(int i=0;i<n;i++)
    {
        getline(cin,ime_kniga);
        getline(cin,avtor);
        cin>>godina_izdavanje;
        cin.ignore();

        //cout<<ime_kniga<<", "<<avtor<<", "<<godina_izdavanje<<endl;
        kniga=Book(ime_kniga,avtor,godina_izdavanje);
        try{
            library+=kniga;
        }
        catch (BookAlreadyExists & b)
        {
            b.message();
        }
    }
    cout << library;
    cout<<endl;


    string author;
    getline(cin, author);

    Book * nova=library.getBooksByAuthor(author,n);

    if(nova == nullptr)
        cout<<"None";
    else
    {
        for(int i=0;i<n;i++)
            cout<<nova[i];
    }

    cout<<*nova; //

    return 0;
}
*/
#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <string>
#include <fstream>
using namespace std;

template<typename T>
void mySwap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

int main() {
    int x = 5;
    int y = 5;
    double a = 3.14;

    std::cout << "Before swapping: x = " << x << ", a = " << a << std::endl;
    //mySwap(x, a);
    std::cout << "After swapping: x = " << x << ", a = " << a << std::endl;

    return 0;
}




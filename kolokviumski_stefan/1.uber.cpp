#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;

class Vehicle
{
    char registracija[9];
    char *ime_vozach;
    int lokacija;
    int max_br_patnici;
    float br_izvozeni_km;

    void copy(const Vehicle & other)
    {
        strcpy(registracija,other.registracija);
        ime_vozach=new char[strlen(other.ime_vozach)+1];
        strcpy(ime_vozach,other.ime_vozach);
        lokacija=other.lokacija;
        max_br_patnici=other.max_br_patnici;
        br_izvozeni_km=other.br_izvozeni_km;
    }

public:
    Vehicle(char *registracija=" ", char *ime_vozach=" ", int lokacija=0, int max_br_patnici=1)
    {
        strcpy(this->registracija,registracija);
        this->ime_vozach=new char[strlen(ime_vozach)+1];
        strcpy(this->ime_vozach,ime_vozach);
        this->lokacija=lokacija;
        this->max_br_patnici=max_br_patnici;
        this->br_izvozeni_km=0;
    }

    Vehicle(const Vehicle & other)
    {
        copy(other);
    }

    Vehicle & operator = (const Vehicle & other)
    {
        if(this!=&other)
        {
            delete [] ime_vozach;
            copy(other);
        }
        return *this;
    }

    ~Vehicle()
    {
        delete [] ime_vozach;
    }

    friend ostream & operator << (ostream & out,const Vehicle vehicle)
    {
        return out<<vehicle.registracija<<vehicle.ime_vozach<<" "<<vehicle.lokacija<<vehicle.max_br_patnici<<vehicle.br_izvozeni_km<<endl;
    }

    bool operator == (const Vehicle & other)
    {
        return strcmp(registracija,other.registracija)==0;
    }

    Vehicle & operator +=(int n)
    {
        this->br_izvozeni_km+=n; //nemora ama okej e
        return *this;
    }

    const char *getRegistracija() const {
        return registracija;
    }

    char *getImeVozach() const {
        return ime_vozach;
    }

    int getLokacija() const {
        return lokacija;
    }

    int getMaxBrPatnici() const {
        return max_br_patnici;
    }

    float getBrIzvozeniKm() const {
        return br_izvozeni_km;
    }

    void setLokacija(int lokacija) {
        Vehicle::lokacija = lokacija;
    }



};

class RideApp
{
    char ime[20];
    Vehicle *vozila;
    int br_vozila;

    void copy(const RideApp & other)
    {
        strcpy(ime,other.ime);
        br_vozila=other.br_vozila;
        vozila=new Vehicle[other.br_vozila];
        for(int i=0;i<other.br_vozila;i++)
            vozila[i]=other.vozila[i];
    }

public:
    RideApp(char *ime=" ")
    {
        strcpy(this->ime,ime);
        br_vozila=0;
        vozila=new Vehicle[br_vozila];
    }

    RideApp(const RideApp & other)
    {
        copy(other);
    }

    RideApp & operator = (const RideApp & other)
    {
        if(this!=&other)
        {
            delete [] vozila;
            copy(other);
        }
        return *this;
    }

    ~RideApp()
    {
        delete [] vozila;
    }

    RideApp & operator +=(const Vehicle & v)
    {

        bool klavanje= true; //prvo ova oti mozhi da nema potreba
        for(int i=0;i<br_vozila;i++)
        {
            if(vozila[i]==v)
            {
                klavanje= false;
                break;
            }
        }




        if(klavanje)
        {
            Vehicle *temp=new Vehicle[br_vozila+1];
            for(int i=0;i<br_vozila;i++)
                temp[i]=vozila[i];

            temp[br_vozila]=v;
            br_vozila++;

            delete [] vozila;
            vozila=temp;
        }

        return *this;
    }

    friend ostream & operator << (ostream & out,const RideApp r)
    {
       out<<r.ime<<" "<<r.br_vozila<<endl;
       for(int i=0;i<r.br_vozila;i++)
           out<<r.vozila[i];
        return out;
    }


    void addRide (int area, int passengers, int distanceKm)
    {
        int najmalo_rast,rastojanie;
        int min_index;
        bool first=true;
        for(int i=0;i<br_vozila;i++)
        {
            rastojanie= abs(area-vozila[i].getLokacija());
            if(vozila[i].getMaxBrPatnici()>=passengers)
            {
                if(first)
                {
                    first= false;
                    najmalo_rast=rastojanie;
                    min_index=i;
                }
                if(rastojanie<najmalo_rast || rastojanie==najmalo_rast && vozila[i].getBrIzvozeniKm()<vozila[min_index].getBrIzvozeniKm())
                {
                    najmalo_rast=rastojanie;
                    min_index=i;
                }
            }
        }
        vozila[min_index].setLokacija(area);
        vozila[min_index]+=distanceKm;
    }

};

/*int main()
{
    Vehicle v;
    cout<<v;
    RideApp r;
    cout<<r;
    r+=v;
    cout<<r;

}*/

int main() {
    int testCase;
    cin >> testCase;
    if (testCase == 1) {
        cout << "CONSTRUCTOR Vehicle" << endl;
        Vehicle vehicle("NE1234SA", "Stefan", 5, 4);
        cout << vehicle << endl;
        cout << "CONSTRUCTOR Vehicle OK" << endl;
    } else if (testCase == 2) {
        cout << "COPY-CONSTRUCTOR Vehicle" << endl;
        Vehicle vehicle = Vehicle("NE1234SA", "Stefan", 5, 4);
        cout << vehicle << endl;
        cout << "COPY-CONSTRUCTOR Vehicle OK" << endl;
    } else if (testCase == 3) {
        cout << "DEFAULT CONSTRUCTOR AND OPERATOR = Vehicle" << endl;
        Vehicle vehicle;
        Vehicle vehicle2("NE1234SA", "Stefan", 5, 4);
        vehicle = vehicle2;
        cout << vehicle << endl;
        cout << "DEFAULT CONSTRUCTOR AND OPERATOR = Vehicle OK" << endl;
    } else if (testCase == 4) {
        cout << "CONSTRUCTOR RideApp" << endl;
        char appName[50];
        cin >> appName;
        RideApp app(appName);
        cout << app;
        cout << "CONSTRUCTOR RideApp OK" << endl;
    } else if (testCase == 5) {
        cout << "RideApp signUpVehicle test" << endl;
        char appName[50];
        cin >> appName;
        RideApp app(appName);
        int n;
        cin >> n;
        char ID[9];
        char name[20];
        int location;
        int capacity;
        for (int i = 0; i < n; i++) {
            cin >> ID >> name >> location >> capacity;
            app += Vehicle(ID, name, location, capacity);
        }
        cout << app;
    } else if (testCase == 6) {
        cout << "RideApp addRide test" << endl;
        char appName[50];
        cin >> appName;
        RideApp app(appName);
        int n;
        cin >> n;
        char ID[6];
        char name[20];
        int location;
        int capacity;
        for (int i = 0; i < n; i++) {
            cin >> ID >> name >> location >> capacity;
            app += Vehicle(ID, name, location, capacity);
        }
        cin >> n;
        for (int i = 0; i < n; i++) {
            int area, passengers, kms;
            cin >> area >> passengers >> kms;
            app.addRide(area, passengers, kms);
        }

        cout << app;
    }
    return 0;
}

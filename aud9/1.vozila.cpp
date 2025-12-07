#include<iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
using namespace std;


class Vehicle {
protected:
    int acceleration;
public:
    Vehicle(int acceleration=1)
    {
        this->acceleration = acceleration;
        cout << "VEHICLE CONSTRUCTOR" << endl;
    }

    ~Vehicle() {
        cout << "VEHICLE DESTRUCTOR" << endl;
    }

    virtual void accelerate() {
        cout << "Vehicle accelerating" << endl;
        acceleration += 1;
    }

    int getAcceleration()
    {
        return acceleration;
    }
};

class Car :virtual public Vehicle {
public:

    Car(int acceleration = 1) : Vehicle(acceleration)
    {
        cout << "CAR CONSTRUCTOR" << endl;
    }

    ~Car()
    {
        cout << "CAR DESTRUCTOR" << endl;
    }

    virtual void accelerate()
    {
        cout << "Car accelerating" << endl;
        acceleration += 2;
        /*Vehicle::accelerate(); //mozhi i vaka
        Vehicle::accelerate();*/
    }

    virtual void drive()
    {
        cout<<"The car is driving"<<endl;
    }

};

class Jet :virtual public Vehicle {
public:

    Jet(int acceleration = 1) : Vehicle(acceleration)
    {
        cout << "JET CONSTRUCTOR" << endl;
    }

    ~Jet() {
        cout << "JET DESTRUCTOR" << endl;
    }

    /*virtual void accelerate()
    {
        cout << "Jet accelerating" << endl;
        acceleration += 50;
    }*/

    virtual void fly()
    {
        cout<<"The car is flying"<<endl;
    }
};

class JetCar : public Jet, public Car {
public:
    JetCar()
    {
        cout << "JETCAR CONSTRUCTOR" << endl;
    }

    ~JetCar() {
        cout << "JETCAR DESTRUCTOR" << endl;
    }

    /*void accelerate() override {
        cout << "JetCar accelerating" << endl;
        this->acceleration += 20;
    }*/

    virtual void drive()
    {
        cout<<"JETCAR is driving"<<endl;
    }

    virtual void fly()
    {
        cout<<"JETCAR is flying"<<endl;
    }

};

int main()
{
    JetCar jc;
    jc.fly();
    jc.drive();
    jc.accelerate();
    cout<<jc.getAcceleration()<<endl;
}

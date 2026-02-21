#include<iostream>
#include<string>
using namespace std;

class vehicle
{
    private:
    int speed;

    protected:
    int cost;

    public:
    string color;

    vehicle(int a)
    {
        cout<<"Parameterized Constructor of vehicle class called"<<endl;
    }
    ~vehicle()
    {
        cout<<"Destructor of vehicle class called"<<endl;
    }
};

class car : public vehicle
{
    public:
    int gears;

    car() : vehicle(5)
    {
        cout<<"Constructor of car class called"<<endl;
    }
    ~car()
    {
        cout<<"Destructor of car class called"<<endl;
    }



};

class honda : public car
{
    public:
    int model;

    honda()
    {
        cout<<"Constructor of honda class called"<<endl;
    }
    ~honda()
    {
        cout<<"Destructor of honda class called"<<endl;
    }

};



int main()
{
    vehicle v(4);
    car c;
    honda h;
}

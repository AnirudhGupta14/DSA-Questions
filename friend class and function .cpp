#include<iostream>
using namespace std;

void test();

class car
{
    public:
    void print();
    void update();
};

class bus
{
    public:
    int x;

    protected:
    int y;

    private:
    int z;

    friend void test();
    friend class car;
    friend void car :: print();
};

void car :: print()
{
   bus b;
   b.x = 10;
   b.y = 20;
   b.z = 30;
   cout<<b.x<<" "<<b.y<<" "<<b.z<<endl;
}

void test()
{
    bus b;
    cout<<b.x<<" "<<b.y<<" "<<b.z<<endl;
}

int main()
{
    car c;
    c.print();
    test();
}

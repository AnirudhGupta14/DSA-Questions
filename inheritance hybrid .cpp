#include<iostream>
using namespace std;

class A
{
    public:
    A()
    {
        cout<<"Constructor of A class called"<<endl;
    }
    ~A()
    {
        cout<<"Destructor of A class called"<<endl;
    }
};

class B : virtual public A                                        /// virtual key-word to avoid double copying of class A
{
    public:
    B()
    {
        cout<<"Constructor of B class called"<<endl;
    }
    ~B()
    {
        cout<<"Destructor of B class called"<<endl;
    }



};

class C : virtual public A                                               /// virtual key-word to avoid double copying of class A
{
    public:
    C()
    {
        cout<<"Constructor of C class called"<<endl;
    }
    ~C()
    {
        cout<<"Destructor of C class called"<<endl;
    }

};

class D : virtual public B, virtual public C                                                     /// diamond inheritance
{
    public:
    D()
    {
        cout<<"Constructor of D class called"<<endl;
    }
    ~D()
    {
        cout<<"Destructor of D class called"<<endl;
    }

};

int main()
{
    D d;
}


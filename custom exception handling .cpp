#include<iostream>
#include<exception>
using namespace std;

class MyException : public exception
{
    public:
    virtual const char* what() const throw()
    {
        return "Custom exception occurred";
    }
};

int main()
{
    try
    {
        MyException m;
        throw m;
    }
    catch(MyException &e)
    {
        cout<<"Exception : "<<e.what()<<endl;
    }
}

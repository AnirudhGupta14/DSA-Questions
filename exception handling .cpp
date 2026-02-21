#include<iostream>
#include<string>
using namespace std;

int main()
{
    try
    {
        cout<<"hello"<<endl;
        throw 10;
    }
    catch(char a)
    {
        cout<<"it is a character"<<endl;
    }
    catch(...)
    {
        cout<<"Default exception"<<endl;
    }


}

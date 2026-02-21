#include<iostream>
using namespace std;

class student
{
    int rollno;
    int age;
    public:

    student()
    {

    }

    int getrollno() const   // constant fuctions
    {
        return rollno;
    }
    int getage() const    // constant fuctions
    {
        return age;
    }
    void display() const    // constant fuctions
    {
        cout<<rollno<<"  "<<age<<endl;
    }

};
int main()
{
    student const s1;   // constant object declaration
    s1.display();
    cout<<s1.getrollno()<<"  "<<s1.getage()<<endl;

}


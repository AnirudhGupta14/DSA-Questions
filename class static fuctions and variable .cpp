#include<iostream>
using namespace std;

class student
{
    public:
    int rollno;
    int age;
    static int numbers;   // declaring static variable

    student(int a, int b)
    {
        numbers++;   // updating static variable
        rollno = a;
        age = b;
    }
    void display()
    {
        cout<<rollno<<"  "<<age<<endl;;
    }
    static int getnumbers()   // static function syntax
    {
        return numbers;
    }
};

int student::numbers = 0;    // initiallizing static variable

int main()
{
    student s1(20,100);
    s1.display();
    cout<<student::numbers<<endl;   // printing static variable
    s1.numbers = 20;   // changing value of static variable
    cout<<student::numbers<<endl;
    cout<<s1.numbers<<endl;    // printing static variable value
    cout<<student::getnumbers()<<endl;  // calling static function
}


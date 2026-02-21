#include<iostream>
using namespace std;

class student
{
    public:
    int rollno,age;

    void allocate(int a, int b)
    {
        rollno = a;
        age = b;
    }

    ~ student()
    {
        cout<<"destructor"<<endl;
    }
    void display()
    {
        cout<<rollno<<"  "<<age<<endl;
    }
};

int main()
{
    student s1;
    s1.allocate(1,20);
    s1.display();

    student* s2 = new student;
    (*s2).allocate(2,30);
    (*s2).display();

    delete s2;
}

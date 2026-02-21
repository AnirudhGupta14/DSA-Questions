#include<iostream>
using namespace std;

class student
{
    private:
        int rollno;

    public:
        int age;

        student(int a)
        {
            cout<<this<<endl;
            rollno = a;
        }
        student(int rollno, int age)
        {
            cout<<this<<endl;
            this-> rollno = rollno;
            this-> age = age;
        }

        void display()
        {
            cout<<rollno<<"  "<<age<<endl;
        }
};

int main()
{
    student s1(1);
    cout<<&s1<<endl;
    s1.age = 20;
    s1.display();

    student s2(2,30);
    cout<<&s2<<endl;
    s2.display();

    student s3(3);
    cout<<&s3<<endl;
    s3.age = 40;
    s3.display();

    cout<<endl;

    // copy constructor
    student s4(s2);
    cout<<&s4<<endl;
    s4.display();

    student* s5 = new student(s1);
    (*s5).display();

    student* s6 = new student(*s5);
    (*s6).display();

}

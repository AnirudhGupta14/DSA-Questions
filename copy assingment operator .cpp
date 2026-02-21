#include<iostream>
using namespace std;

class student
{
    private:
        int rollno;

    public:
        int age;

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
    student s1(1,20);
    s1.display();

    student s2(2,30);
    s2.display();

    s2 = s1;
    s2.display();

    student* s3 = new student(3,40);
    (*s3).display();

    s1 = *s3;
    s1.display();
}


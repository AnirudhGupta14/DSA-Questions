#include<iostream>
using namespace std;

class student
{
    public:
    int const rollno;
    int &j;
    int age;
    student(int a, int b) : rollno(a),j(age)
    {
        age = b;
    }
    void display()
    {
        cout<<rollno<<"  "<<age<<"   "<<j<<endl;
    }

};
int main()
{
    student s1(20,100);
    s1.display();
    s1.age = 2;
    s1.display();
}

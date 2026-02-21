#include<iostream>
using namespace std;

/// Const & Reference varaible
class Student
{
    public:
    const int rollno;
    int &age;

    Student(int a, int b) : rollno(a), age(b)
    {

    }
};


int main() {
    Student s1(100, 23);
    cout<<s1.rollno<<" "<<s1.age<<endl;
    s1.age = 40;
    cout<<s1.rollno<<" "<<s1.age<<endl;
}

/// Const Function and Const objects
class Student {
    public :

    int rollNumber;
    int age;

};


int main() {
    Student s1;

    Student const s2 = s1;

    s1.rollNumber = 101;
    s1.age = 20;

    cout << s2.rollNumber << " " << s2.age;
}


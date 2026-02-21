#include<iostream>
#include<cstring>
using namespace std;
class student
{
    public:
    char *name;
    int age;
        student(int a,char* b)
        {
            age = a;
            name = new char[strlen(b)+1];
            strcpy(name,b);
        }
        void display()
        {
            cout<<name<<"  "<<age<<endl;
        }
        student(student const &x)
        {
            age = x.age;
            name = new char[strlen(x.name)+1];
            strcpy(name,x.name);
        }

};
int main()
{
    char name[100] = "abcd";
    student s1(12,name);
    s1.display();
    name[3] = 'e';
    student s2(20,name);
    s2.display();
    s1.display();
    student s3(s1);
    s3.name[0] = 'x';
    s3.display();
    s1.display();
}

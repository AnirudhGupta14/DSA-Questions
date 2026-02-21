#include<iostream>
using namespace std;

class ComplexNumbers
{
    int real;
    int imaginary;
    public:
    ComplexNumbers(int a, int b)
    {
        real = a;
        imaginary = b;
    }
    void plus(ComplexNumbers const &x)
    {
        int temp1 = real + x.real;
        int temp2 = imaginary + x.imaginary;
        real = temp1;
        imaginary = temp2;
    }
    void multiply(ComplexNumbers const &y)
    {
        int ans1 = (real * y.real) - (imaginary * y.imaginary);
        int ans2 = (real * y.imaginary) + (imaginary * y.real);
        real = ans1;
        imaginary = ans2;
    }
    void print()
    {
        cout<<real<<" "<<"+"<<" "<<"i"<<imaginary;
    }
};

int main()
{
    int real1, imaginary1, real2, imaginary2;

    cin >> real1 >> imaginary1;
    cin >> real2 >> imaginary2;

    ComplexNumbers c1(real1, imaginary1);
    ComplexNumbers c2(real2, imaginary2);

    int choice;
    cin >> choice;

    if(choice == 1) {
        c1.plus(c2);
        c1.print();
    }
    else if(choice == 2) {
        c1.multiply(c2);
        c1.print();
    }
    else {
        return 0;
    }
}

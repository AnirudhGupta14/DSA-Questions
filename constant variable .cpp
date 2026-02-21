#include<iostream>
using namespace std;
int main()
{
    int const i=12;
    int const &j=i;
    cout<<j;

    int a=10;
    int * const k=&a;
    cout<<k;
}



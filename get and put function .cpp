#include<iostream>
using namespace std;
int main()
{
    char c;
    cin.get(c);
    while(c!='$')
    {
    cout.put(c);
    cin.get(c);
    }
}


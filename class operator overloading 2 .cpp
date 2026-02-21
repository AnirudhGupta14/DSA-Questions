#include<iostream>
using namespace std;

class fraction
{
    int num;
    int dem;

    public:
        fraction(int a, int b)
        {
            num = a;
            dem = b;
        }

        void print()
        {
            cout<<num<<"/"<<dem<<endl;
        }
        void simplify()
        {

            int j = min(num,dem);
            int ans = 1;
            for(int i=1; i<=j; i++)
            {
                if(num%i==0 && dem%i==0)
                {
                    ans = i;
                }
            }
            num = num/ans;
            dem = dem/ans;
        }
         fraction& operator++()   // return by reference
        {
            num = num + dem;
            simplify();
            return (*this);   // first = 700; second = 700;
        }
};

int main()
{
    fraction f1(10,2);   // f1 = 700;
    fraction f2 = ++(++f1);
    f2.print();
    f1.print();
}

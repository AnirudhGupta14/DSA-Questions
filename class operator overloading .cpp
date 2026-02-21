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

        fraction add(fraction const &f2)    // return fraction function
        {
          int temp2 = (this->dem)*f2.dem;
          int x = temp2/this->dem;
          int y = temp2/f2.dem;
          int temp1 = x*(this->num) + y*f2.num;

          fraction f3(temp1,temp2);
          f3.simplify();
          return f3;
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
        fraction multiply(fraction const &x)   // multiply fuction to return function
        {
            int ans1 = num*x.num;
            int ans2 = dem*x.dem;
            fraction f4temp(ans1,ans2);
            f4temp.simplify();
            return f4temp;
        }
        fraction operator+ (fraction const &f2) const  // operator function of (+)
        {
          int temp2 = (this->dem)*f2.dem;
          int x = temp2/this->dem;
          int y = temp2/f2.dem;
          int temp1 = x*(this->num) + y*f2.num;

          fraction f3(temp1,temp2);
          f3.simplify();
          return f3;
        }
        fraction operator* (fraction const &x) const
        {
            int ans1 = num*x.num;
            int ans2 = dem*x.dem;
            fraction f4temp(ans1,ans2);
            f4temp.simplify();
            return f4temp;
        }
        bool operator==(fraction const &f2) const
        {
            if(num==f2.num && dem==f2.dem)
            {
                return true;
            }
            return false;
        }
        fraction operator++()
        {
            num = num + dem;
            simplify();
            return (*this);
        }
        void operator++()
        {
            num = num + dem;
            simplify();
        }

};

int main()
{
    fraction f1(10,2);
    fraction f2(15,4);
    fraction f3 = f1.add(f2);
    f1.print();
    f2.print();
    f3.print();
    fraction f4 = f1 + f2;
    cout<<endl;
    f4.print();
    fraction f5 = f1.multiply(f2);
    cout<<endl;
    f1.print();
    f2.print();
    f5.print();
    cout<<endl;
    fraction f6 = f1*f2;
    f6.print();
    bool ans = f1==f2;
    cout<<endl;
    cout<<ans<<endl;
    fraction f7 = ++f1;    // pre increment operator return
    cout<<endl;
    f7.print();
    f1.print();
    cout<<endl;
    ++f1;    // pre increment operator void
    f1.print();
}


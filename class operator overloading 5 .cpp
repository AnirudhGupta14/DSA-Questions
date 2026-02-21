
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
         fraction& operator+=(fraction const &f2)
        {
          int temp2 = (this->dem)*f2.dem;
          int x = temp2/this->dem;
          int y = temp2/f2.dem;
          int temp1 = x*(this->num) + y*f2.num;
          num = temp1;
          dem = temp2;
          simplify();
          return (*this);
        }
};

int main()
{
    fraction f1(10,3);
    fraction f2(5,2);
    (f1+=f2)+=f2;
    f1.print();
}

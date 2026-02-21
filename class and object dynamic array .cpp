#include<iostream>
using namespace std;

class dynamicarray    // declaration of class with class members
{
    int* array;
    int index;
    int size;

    public:

    dynamicarray(dynamicarray const &x)      // copy constructor
    {
        index = x.index;
        size = x.size;
        array = new int[x.size];   // copying data of one array to another
        for(int i=0; i<x.index; i++)
        {
           array[i] = x.array[i];
        }
    }
    dynamicarray(int num)     // basic constructor
    {
        array = new int[num];
        index = 0;
        size = num;
    }
    void operator = (dynamicarray const &x)    // copy assignment operator
    {
        index = x.index;
        size = x.size;
        array = new int[x.size];    // copying data of one array to another
        for(int i=0; i<x.index; i++)
        {
           array[i] = x.array[i];
        }
    }
    void add(int element)
    {
        if(index==size)
        {
            int* temparray = new int[size*2];
            for (int i=0; i<size; i++)
            {
                temparray[i] = array[i];
            }
            size = size*2;
            delete [] array;
            array = temparray;
        }
        array[index] = element;
        index++;
    }

    int getelement(int i)
    {
        if(i<index)
        {
            return array[i];
        }
        else
        {
            return -1;
        }
    }
    void add(int i, int element)
    {
        if(i<index)
        {
            array[i] = element;
        }
        else if(i==index)
        {
            add(element);
        }
        else if(i>index)
        {
            return;
        }
    }
    void print()
    {
        for (int i=0; i<index; i++)
        {
            cout<<array[i]<<"  ";
        }
        cout<<endl;
    }
};

int main()
{
    dynamicarray d1(5);
    d1.add(10);
    d1.add(20);
    d1.add(30);
    d1.add(40);
    d1.print();
    dynamicarray d2(d1);     // calling copy constructor
    d2.add(50);
    d2.add(60);
    d2.print();
    d1.add(0);
    d1.add(100);
    d1.print();
    d2.add(400);
    d2.print();
    dynamicarray d3(1);
    d3 = d1;       // calling copy assignment operator
    d1.add(1000);
    d3.add(1);
    d3.print();
}

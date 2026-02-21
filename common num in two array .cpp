#include <iostream>
#include<algorithm>
using namespace std;

void intersection(int input1[], int input2[], int size1, int size2)
{
  int i,j,c=0;
    bool d = false;
    for(j=0;j<size1;j++)
    {
for(i=0;i<size2;i++)
{
    if(input1[j]==input2[i])
    {
        cout<<input1[j]<<" ";
        input2[i] = -1;
        break;
    }
}
    }
}

int main()
{
		int size1, size2;

		cin >> size1;
		int input1[2000000];

		for (int i = 0; i < size1; i++)
		{
			cin >> input1[i];
		}

		cin >> size2;
		int input2[2000000];

		for (int i = 0; i < size2; i++)
		{
			cin >> input2[i];
		}
		intersection(input1, input2, size1, size2);

}

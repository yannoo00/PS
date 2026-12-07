#include <iostream>
#include <algorithm>

int arr[1000001][2];
int players[100000];
using namespace std;

int main(void)
{
	int n;
	cin >> n;
	
	int k;
	
	for(int i=0; i<n; i++)
	{
		cin >> players[i];
		arr[players[i]][0] = 1;
	}
	
	for(int i=0; i<n; i++)
	{
		for(int j=2; j*players[i]<=1000000; j++)
		{
			if(arr[players[i]*j][0] == 1)
			{
				arr[players[i]*j][1] -= 1; //Enemy point -1
				arr[players[i]][1] += 1; //My point +1
			}
		}
	}
	
	for(int i=0; i<n; i++)
	{
		cout << arr[players[i]][1] <<" ";
	}
	
}

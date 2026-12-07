#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

int n;
int arr[2][1000001];

int main(void)
{
	int ans;
	cin >> n;
	
	if(n==1)
	{
		cout<<0<<"\n"<<1;
		return 0;
	}
	
	arr[0][1] = 0; arr[0][2] = 1; arr[0][3] = 1;
	arr[1][1] = 0; arr[1][2] = 1; arr[1][3] = 1;
	
	int temp;
	
	for(int i=4; i<=1000000; i++)
	{
		arr[0][i] = arr[0][i-1]+1;
		arr[1][i] = i-1;
		
		if(i%2==0)
		{
			if(arr[0][i/2]+1<arr[0][i])
			{
				arr[0][i] = arr[0][i/2]+1;
				arr[1][i] = i/2;
			}
		}
		if(i%3==0)
		{
			if(arr[0][i/3]+1<arr[0][i])
			{
				arr[0][i] = arr[0][i/3]+1;
				arr[1][i] = i/3;
			}
			
		}
		
		if(i==n)
			break;
	}
	
	cout << arr[0][n] <<"\n";
	
	queue<int> q;
	
	
	int k=n;
	
	q.push(n);
	
	while(true)
	{	
		if(k==1)
			break;
		
		k = arr[1][k];		
		q.push(k);
		
		if(k==1)
			break;
	}
	
	while(!q.empty())
	{
		cout << q.front() << " ";
		q.pop();
	}
}

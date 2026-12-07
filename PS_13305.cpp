#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n;
int vertex[100000];
long long int edge[100000];

long long int sum;

int main(void)
{
	cin >> n;
	for(int i=0; i<n-1; i++)
	{
		cin >> edge[i]; 
	}
	for(int i=0; i<n; i++)
	{
		cin >> vertex[i];
	}
	
	int idx = 0;
	long long int cheapest = vertex[idx];
	while(idx < n-1)
	{
		sum += cheapest * edge[idx++];
		
		if(cheapest > vertex[idx])
		{
			cheapest = vertex[idx];
		}
	}
	cout << sum;
}

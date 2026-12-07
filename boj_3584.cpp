#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>
#include <queue>

using namespace std;

int t, n, a, b, v1, v2;
int parent[10001];
int cnt[10001];

int main(void)
{
	cin >> t;
	
	for(int test = 0; test < t; test++)
	{
		cin >> n;
		for(int i=0; i<10001; i++)
		{
			parent[i] = i;
			cnt[i]=0;
		}
		for(int i=0; i<n-1; i++)
		{
			cin >> a >> b;
			
			parent[b] = a;
		}
		cin >> v1 >> v2;
		
		while(true)
		{
			cnt[v1]++;
			
			if(parent[v1]==v1)
			{
				break;
			}
			
			v1 = parent[v1];
		}
		while(true)
		{
			cnt[v2]++;
			
			if(cnt[v2]>1)
			{
				cout << v2 << "\n";
				break;
			}
			
			v2 = parent[v2];
		}
	}
}

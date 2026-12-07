#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <stack>

using namespace std;

int k, n , m , f1, f2;
int friends[901][901];

vector<int> v;

void Recursion(int man, int count)
{	
	if(count == k)
	{
		for(int i=0; i<v.size(); i++)
		{
			cout << v[i] << "\n";
		}
		exit(0);
	}
	
	bool friendship = true;
	
	for(int i = man+1; i<=n; i++)
	{
		friendship = true;
		
		for(int idx=0; idx<v.size(); idx++)  //자기자신 이외에 것들 검사
		{
			if(!friends[i][v[idx]])
			{
				friendship = false;
				break;
			}
		}		
		
		if(!friendship)
			continue;
		
		v.push_back(i);
		Recursion(i, count+1);
		v.pop_back();
	}
}

int main(void)
{
	cin >> k >> n >> m;
	
	for(int j=0; j<m; j++)
	{
		cin >> f1 >> f2;
		friends[f1][f2] = 1;
		friends[f2][f1] = 1;
	}

	Recursion(0, 0);
	
	cout << -1;
}

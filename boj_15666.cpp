#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int arr[10001];
int n, m;

vector <int> box;

void DFS(int idx, int depth)
{
	
	if(depth > m)
	{
		for(int a: box)
			cout<< a << " ";
		cout<<"\n";
		return;
	}

		
	for(int i= idx; i<10001; i++)
	{
		if(arr[i]==0)
			continue;
		
		arr[i]--;
		
		box.push_back(i);
		
		DFS(i,depth+1);	
		
		box.pop_back();
		
		arr[i]++;
	}
}

int main(void)
{
	cin >> n >> m;
	
	int k;
	for(int i=0; i<n; i++)
	{
		cin >> k;
		arr[k]+=10001;
	}	
	
	
	DFS(0,1);
}

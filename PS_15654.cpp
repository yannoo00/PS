#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int arr[8];
int n, m;
int visited[8];

vector <int> box;

void DFS(int idx, int depth)
{
	
	if(depth == m)
	{
		for(int i=0;i<box.size();i++)
			cout<<box[i]<<" ";
		
		cout<<arr[idx];
		cout<<"\n";
		return;
	}

	visited[idx] = true;
	
	//cout << arr[idx] << " ";
	box.push_back(arr[idx]);
	
	for(int i=0; i<n; i++)
	{
		if(visited[i])
			continue;
		else
		{
			DFS(i,depth+1);	
		}
	}
	
	box.pop_back();
	visited[idx] = false;
}

int main(void)
{
	cin >> n >> m;
	
	for(int i=0; i<n; i++)
		cin >> arr[i];
	
	sort(arr, arr+n);
	
	for(int i=0; i<n; i++)
		DFS(i,1);	
}

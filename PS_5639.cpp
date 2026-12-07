#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int arr[10000];
int tree[2][1000001];

void Postorder(int node)
{
	if(node == 0)
		return;
	
	Postorder(tree[0][node]);
	Postorder(tree[1][node]);
	
	cout << node<<"\n";
}

int main(void)
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);	
	
	
	int idx = -1;	
	
	while(!cin.eof())
	{
		idx++;
		cin >> arr[idx];
	}		
	
	int MAX=arr[0];
	
	for(int i=1; i<=idx; i++)
	{
		if(arr[i]>MAX)
		{
			tree[1][MAX] = arr[i];
			MAX = arr[i];
		}
		
		else if(arr[i]<arr[i-1])
		{
			tree[0][arr[i-1]] = arr[i];
		}
		
	
		else if(arr[i]>arr[i-1])
		{
			int ancestor = i - 2;
			
			while(arr[ancestor]<arr[i])
					ancestor--;
			
			if(!tree[1][tree[0][arr[ancestor]]])
				tree[1][tree[0][arr[ancestor]]] = arr[i];
			
			else
			{
				int parent = tree[1][tree[0][arr[ancestor]]];
				while(tree[1][parent]!=0)
					parent = tree[1][parent];
				tree[1][parent] = arr[i];
			}
		}
	}
	
	
	Postorder(arr[0]);
}

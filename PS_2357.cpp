#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>

using namespace std;

int n, m, v1, v2;
int arr[100001];
int tree1[400001];
int tree2[400001];

int MakingTree(int begin, int end, int idx, int tree[], int sign)
{
	if(begin == end)
	{
		return tree[idx] = arr[begin] * sign;
	}
	
	int mid = (begin + end)/2;
	
	return tree[idx] = max(MakingTree(begin, mid, idx*2, tree, sign),
	 MakingTree(mid+1, end, idx*2+1, tree, sign));
}

int Search(int begin, int end, int tree[], int idx)
{
	int mid = (begin + end)/2;
	
	if(begin > v2 || end < v1)
		return -1987654321;
	if(begin >= v1 && end <= v2)
		return tree[idx];
	else
	{
		return max(Search(begin, mid, tree, idx*2), Search(mid+1, end, tree, idx*2+1));
	}
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> n >> m ;
	for(int i=1; i<=n; i++)
	{
		cin >> arr[i];
	}
	
	MakingTree(1, n, 1, tree1, 1);
	MakingTree(1, n, 1, tree2, -1);
	
	for(int i=0; i<m; i++)
	{
		cin >> v1 >> v2;
		cout << -Search(1, n, tree2, 1) << " " << Search(1, n, tree1, 1) << "\n";
	}
}

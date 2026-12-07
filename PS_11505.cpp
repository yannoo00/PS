#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <map>

using namespace std;

int n, m, k, type, v1, v2;
int INF = 1000000007;
int arr[1000001];
map<pair<int, int>, long long> tree;

long long MakingTree(int begin, int end)
{
	if(begin == end)
	{
		return tree[{begin, end}] = arr[begin];
	}
	
	int mid = (begin+end)/2;
	
	return tree[{begin, end}] = (MakingTree(begin, mid)%INF * MakingTree(mid+1, end)%INF )%INF;
}

long long Amend(int begin, int end)
{
	int mid = (begin + end)/2;
	if(begin == end && begin == v1)
		return tree[{begin, end}] = v2; //arr[v1]->v2
	if(begin <= v1 && v1 <= end)
		return tree[{begin, end}] = ( Amend(begin, mid)%INF * Amend(mid+1, end)%INF )%INF;
	else
		return tree[{begin, end}];
}

long long Search(int begin, int end)
{
	if(begin >= v1 && end <= v2)
	{
		return tree[{begin, end}];
	}
	if(begin > v2 || end < v1)
	{
		return 1;
	}
	else
	{
		int mid = (begin+end)/2;
		return ( Search(begin, mid)%INF * Search(mid+1, end)%INF ) % INF;
	}
}

int main(void)
{
ios::sync_with_stdio(false); cin.tie(NULL);

	cin >> n >> m >> k;
	
	for(int i=1; i<=n; i++)
	{
		cin >> arr[i];	
	}
	
	MakingTree(1,n);
	
	for(int i=1; i<=m+k; i++)
	{
		cin >> type >> v1 >> v2;
		if(type == 1)
		{
			arr[v1] = v2;
			Amend(1, n);
		}
		else
		{
			cout << Search(1,n) <<"\n";
		}
	}
}

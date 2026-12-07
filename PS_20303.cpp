#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int arr[30001];
int dp[30001][3001];
int parent[30001];
int parent_sum[30001][2];
int visited[30001] = { 0, };

vector<int> p;

int n, m, k;

int Find_Parent(int k)
{
	if(parent[k] == k)
		return k;
	return parent[k] = Find_Parent(parent[k]);
}

int main(void)
{
	cin >> n >> m >> k;
	
	for(int i=1; i<=30000; i++)
		parent[i] = i;
	for(int i=0; i<=n; i++)	
		visited[i]=0;
	for(int i=0; i<=n; i++)
	{
		parent_sum[i][0] = 0;
		parent_sum[i][1] = 0;
	}
		
	for(int i=1; i<=n; i++)
		cin >> arr[i];
		
	int f1, f2, pf1, pf2;
	for(int i=1; i<=m; i++)
	{
		cin >> f1 >> f2;
		
		f1 = Find_Parent(f1); 
		f2 = Find_Parent(f2);
		if( f1 > f2)
			parent[f2] = f1;
		else
			parent[f1] = f2;
	}
	
	p.emplace_back(0);
	int tmp=0;
	for(int i=1; i<=n; i++)
	{		
		tmp = Find_Parent(i);
		
		parent_sum[tmp][0] += arr[i]; //캔디 수
		parent_sum[tmp][1] ++; //아이들 수
		
		if(visited[tmp]==0)
		{
			p.emplace_back(tmp);
			visited[tmp] = 1;
		}
	}
	
	int idx = 0;
	int MAX = 0;
	for(int i=1; i<=p.size(); i++)
	{
		idx = p[i];
		
		for(int j=1; j<k; j++)
		{
			if(j >= parent_sum[idx][1])
			{
				dp[i][j] = max(dp[i-1][j], dp[i-1][j-parent_sum[idx][1]]+parent_sum[idx][0]);	
			}
			else
				dp[i][j] = dp[i-1][j];
		
		MAX = max(dp[i][j], MAX);
		}
	}

	
	cout << MAX;
}

#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

int n, p, c;
int mini = 987654321;
int dp[1000001][2];
vector<int> tree[1000001];

int EarlyAdaptor(int root, int EA, int parent)
{	
	if(dp[root][EA] > -1)
		return dp[root][EA];
		
	int cnt = 0;
	int next = 0;

	for(int i=0; i<tree[root].size(); i++)
	{
		next = tree[root][i];
		if(next == parent)
			continue;
		
		if(EA == 0)
			cnt += EarlyAdaptor(next, 1, root);
		else
			cnt += min(EarlyAdaptor(next, 0, root), EarlyAdaptor(next, 1, root));
	}
	return dp[root][EA] = cnt + EA;
}

int main(void)
{
	cin >> n;
	for(int i=1; i<n; i++) //트리:노드가 n개이므로 간선은 n-1개.
	{
		cin >> p >> c;
		tree[p].push_back(c); //부모, 자식 관계가 명시되있지 않다. 한 곳에만 push하면 안된다.
		tree[c].push_back(p);
	}

	for(int i=0; i<=n; i++) //dp값들은 -1로 초기화.
	{
		dp[i][0] = -1;
		dp[i][1] = -1;
	}	

	cout << min(EarlyAdaptor(1, 1, 0), EarlyAdaptor(1, 0, 0)); //루트(아무거나 루트로 잡으면 된다)가 EA일때/아닐때
}

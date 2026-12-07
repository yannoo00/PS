#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

int n, p, c, cost;
vector<pair<int, int>> tree[10001];
int maxi = -1;
int each[10001];

int Recursion(int root)
{
	if(each[root]>-1)
		return each[root];
	if(tree[root].size() == 0)
		return each[root] = 0;
	
	int longest = 0, sub = 0;
	vector<int> cand;
	for(int i=0; i<tree[root].size(); i++)
	{
		sub = Recursion(tree[root][i].first) + tree[root][i].second;
		if(longest < sub)
			longest = sub;
	}
	return each[root] = longest;
}

int main(void)
{
	cin >> n;
	
	for(int i=1; i<n; i++)
	{
		cin >> p >> c >> cost;
		tree[p].push_back({c, cost});
		each[i] = -1;
	}each[n] = -1;
	
	int sum;
	vector<int> cand;
	
	for(int i=1; i<=n; i++)
	{
		cand.clear();
		sum = 0;

		for(int j=0; j<tree[i].size(); j++)
			cand.push_back(Recursion(tree[i][j].first) + tree[i][j].second); 
		
		sort(cand.begin(), cand.end());
		if(cand.size() > 1)
			sum = cand[cand.size()-1] + cand[cand.size()-2];		
		else if(cand.size()==1)
			sum = cand[0];
		
		if(sum > maxi)
			maxi = sum;
	}

	cout << maxi;
}

#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

int v;
int maxi = 0;
int longest[100001];
vector<pair<int, int>> edge[100001];

int Recursion(int root, int parent)
{
	if(longest[root]>-1)
		return longest[root];
	
	int d = 0;
	vector<int> cand;
	for(int i=0; i<edge[root].size(); i++)
	{
		if(edge[root][i].first == parent)
			continue;
		
		cand.push_back(Recursion(edge[root][i].first, root) + edge[root][i].second);
	}
	sort(cand.begin(), cand.end());
	
	if(cand.size()>0)
		d = cand[cand.size()-1];
	int sum = d;
	if(cand.size()>1)
		sum += cand[cand.size()-2];
	
	if(maxi < sum) maxi = sum;
	
	return longest[root] = d;
}

int main(void)
{
	cin >> v;
	
	int p, c, dist;
	for(int i=1; i<=v; i++)
	{
		longest[i] = -1;
		cin >> p;
		while(true)
		{
			cin >> c;
			if(c == -1) break;
			cin >> dist;
			
			edge[p].push_back({c, dist});
			//edge[c].push_back({p, dist});
		}
	}	
	Recursion(1, 0);

	cout << maxi;
}

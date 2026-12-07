#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <vector>
#include <queue>

using namespace std;

vector<int> ans;
int parent[200001];

int Find(int vertex)
{
	if(parent[vertex] == vertex)
		return vertex;
	else
		return parent[vertex] = Find(parent[vertex]);
}

int main(void)
{
	while(true)
	{
		int n, m, x, y, z;
		int total = 0;
		int sum = 0;
		priority_queue<pair<int, pair<int, int>>> pq;		
		
		cin >> n >> m;
		if(n == 0 && m == 0)
			break;
		
		for(int i=0; i<n; i++)
		{
			parent[i] = i;
		}

		for(int i=0; i<m; i++)
		{
			cin >> x >> y >> z;
			total += z;

			pq.push({-z, {x, y}});
		} 
		int p1, p2, cost, v1, v2;

		while(!pq.empty())
		{
			cost = pq.top().first * -1;
			v1 = pq.top().second.first;
			v2 = pq.top().second.second;
			pq.pop();

			p1 = Find(v1);
			p2 = Find(v2);
			if( p1 == p2 )
				continue;

			parent[p2] = p1;
			sum += cost;
		}
		ans.push_back(total - sum);	
	}
	
	for(auto x : ans)
		cout << x <<"\n";
}

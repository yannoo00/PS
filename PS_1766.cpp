#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>

using namespace std;

int n, m, v1, v2;
bool selected[32001];
vector<int> edge[32001];
vector<int> ans;
priority_queue<int> pq;
int prior_subject[32001];

int main(void)
{
	cin >> n >> m;
	
	for(int i=0; i<m; i++)
	{
		cin >> v1 >> v2;
		edge[v1].push_back(v2);
		selected[v2] = true;
		prior_subject[v2]++;
	}
	for(int i=1; i<=n; i++)
	{
		if(!selected[i])
			pq.push(-i);
	}
	
	int vertex;
	while(!pq.empty())
	{
		vertex = -pq.top();
		ans.push_back(vertex);
		pq.pop();
		
		for(int i=0; i<edge[vertex].size(); i++)
		{
			int next = edge[vertex][i];
			
			prior_subject[next]--;
			if(prior_subject[next]==0)
				pq.push(-next);	
		}
	}
	
	for(auto iter : ans)
	{
		cout << iter << " ";
	}
}

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <string>
#include <stack>

using namespace std;

int n, m, from, to, cost, departure, arrival;
int mini[1001];
int parent[1001][2]; // 0 -> previous, 1 -> numbers of previous cities

vector<pair<int, int>> edge[1001];
priority_queue< pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pq;

int main(void)
{
	cin >> n >> m;
	
	for(int i=0; i<m; i++)
	{
		cin >> from >> to >> cost;
		edge[from].push_back({cost, to});
	}
	for(int i=0; i<1001; i++)
	{
		parent[i][0] = i;
		parent[i][1] = 1;
		mini[i] = 987654321;
	}
	
	cin >> departure >> arrival;
	pq.push({0, departure});
	mini[departure] = 0;
	
	int vertex, cost, nextV, nextC;
	while(!pq.empty())
	{
		vertex = pq.top().second;
		cost = pq.top().first;
		pq.pop();
		
		if(vertex == arrival)
		{
			cout << cost << endl;
			cout << parent[vertex][1] << endl;
			stack<int> s;
			int prev = vertex;
			while(prev != parent[prev][0])
			{
				s.push(prev);
				prev = parent[prev][0];
			}
			cout << departure;
			while(!s.empty())
			{
				cout << " " << s.top();
				s.pop();
			}
			break;
		}
		
		if(cost > mini[vertex]) continue;
		
		for(int i=0; i<edge[vertex].size(); i++)
		{
			nextV = edge[vertex][i].second;
			nextC = edge[vertex][i].first + cost;
			
			if(mini[nextV] > nextC)
			{
				mini[nextV] = nextC;
				pq.push({nextC, nextV});
				parent[nextV][0] = vertex;
				parent[nextV][1] = parent[vertex][1]+1;
			}
		}
	}
}

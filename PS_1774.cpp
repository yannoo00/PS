#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <vector>
#include <queue>
#include <string>
#include <cmath>
#include <iomanip>

using namespace std;

int parent[1001];
bool connection[1001][1001];
double length = 0;

int n, m, x, y, v1, v2, p1, p2;
priority_queue<pair<double, pair<int, int>>> pq;
vector<pair<double, double>> vertex;

double Dist(double x1, double y1, double x2, double y2)
{	
	return sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2));	
}
int Find(int v)
{
	if(parent[v] == v)
		return v;
	
	return parent[v] = Find(parent[v]);
}

int main(void)
{
	cin >> n >> m; 
	vertex.push_back({0,0});
		
	for(int i=0; i<n; i++)
	{
		cin >> x >> y;
		vertex.push_back({x, y});
		
		parent[i] = i;
	}
	for(int i=0; i<m; i++)
	{
		cin >> v1 >> v2;
		p1 = Find(v1);
		p2 = Find(v2);
		if(p1 != p2)
			parent[p2] = p1;

		connection[v1][v2] = true;
	}
	
	for(int i=1; i<=n; i++)
	{
		for(int j=i; j<=n; j++)
		{
			if(i == j) continue;
			
			if(!connection[i][j])
			{
				pq.push({-Dist(vertex[i].first, vertex[i].second, vertex[j].first, vertex[j].second), {i, j}});
			}
		}
	}
	
	double cost;
	while(!pq.empty())
	{
		cost = -pq.top().first;
		v1 = pq.top().second.first;
		v2 = pq.top().second.second;
		pq.pop();
		
		p1 = Find(v1);
		p2 = Find(v2);
		if(p1 != p2)
		{
			parent[p2] = p1;
			length += cost;
		}
	}
	cout << setprecision(2) << fixed;
	cout<< length;
}

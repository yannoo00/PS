#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int n, m, a, b, c, sum;
int parent[1001];

priority_queue< pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>> > pq;

int FindParent(int v)
{
	 if(parent[v] == v)
	 return v;
	 else
	 return parent[v] = FindParent(parent[v]);
}

int main()
{    
	 cin >> n >> m;
	 for(int i=0; i<1001; i++) parent[i] = i;

	 for(int i=0; i<m; i++)
	 {
	 cin >> a >> b >> c; //a->b가 c비용

	 pq.push({c, {a, b}});
	 }

	 while(!pq.empty())
	 {
	 int cost = pq.top().first;
	 int v1 = pq.top().second.first;
	 int v2 = pq.top().second.second;
	 pq.pop();

	 int p1 = FindParent(v1);
	 int p2 = FindParent(v2);
	 
	 if(p1 == p2)
	 continue;
	 
	 parent[p2] = p1;
	 sum += cost;
	 }

	 cout << sum;
}

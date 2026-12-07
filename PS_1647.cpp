#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

vector<pair<int, pair<int, int>>> v;

int n, m;
int sum = 0;
int p[100001];
int MAX = 0;
int cnt = 0;
int a, b, c;	
int sp, ep, cost;

int Parent(int vertex)
{
	while(p[vertex] != vertex)
		vertex = p[vertex];
	
	return vertex;
}

int Parent2(int vertex)
{
	if(p[vertex]==vertex)
		return vertex;
	else
		return p[vertex] = Parent2(p[vertex]);
}

int main(void)
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	v.reserve(1000000);
	
	for(int i=0; i<100001; i++)
	{
		p[i] = i;
	}
	
	cin >> n >> m;
	
	
	for(int i=0; i<m; i++)
	{
		cin >> a >> b >> c;
		v.emplace_back(make_pair(c, make_pair(a, b)));
	}
	
	sort(v.begin(), v.end());
	
	for(int i=0; i<m; i++)
	{
		if(cnt == n-1)
			break;
		 
		sp = Parent2(v[i].second.first);
		ep = Parent2(v[i].second.second);
		cost = v[i].first;
		 
		if(sp == ep)
			continue;
		
		p[ep] = sp;
		sum += cost;

		if(cost > MAX)
			MAX = cost;
		
		cnt++;
	}
	
	cout << sum-MAX; 
}

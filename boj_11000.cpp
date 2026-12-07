#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>

using namespace std;

int n, t1, t2, maxi;
int cnt = 1;
vector<pair<int, int>> v;
priority_queue<int, vector<int>, greater<int>> q;

int main(void)
{
ios::sync_with_stdio(false); cin.tie(NULL);	
	
	cin >> n;
	for(int i=0; i<n; i++)
	{
		cin >> t1 >> t2;
		v.push_back({t1, t2});
	}
	sort(v.begin(), v.end());
	q.push(v[0].second);
	
	for(int i=1; i<n; i++)
	{
		q.push(v[i].second);
		
		while(!q.empty() && q.top()<=v[i].first)
		{
			q.pop();
		}
		int tmp = q.size();
		if(tmp > maxi)
			maxi = tmp;
	}
	cout << maxi;
}

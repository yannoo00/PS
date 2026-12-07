#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int n, t, pre;
int cost[501];
int MIN[501];

int indegree[501];
vector<int> nxt_build[501];
vector<int> pre_build[501];
queue<int> q;
vector<int> sorted;

int main()
{   
	 cin >> n;
	 for(int i=1; i<=n; i++)
	 {
	 cin >> t;
	 cost[i] = t;

	 while(true)
	 {
	 cin >> pre;
	 if(pre == -1)
	 break;
	 
	 nxt_build[pre].push_back(i);
	 pre_build[i].push_back(pre);
	 indegree[i]++;
	 }
	 }

	 for(int i=1; i<=n; i++)
	 {
	 if(!indegree[i])
	 {
	 q.push(i);
	 //break;
	 }
	 }

	 while(!q.empty())
	 {
	 int idx = q.front();
	 q.pop();
	 sorted.push_back(idx);

	 for(int i=0; i<nxt_build[idx].size(); i++)
	 {
	 if(!indegree[nxt_build[idx][i]]) continue;
	 
	 indegree[nxt_build[idx][i]]--;

	 if(!indegree[nxt_build[idx][i]])
	 q.push(nxt_build[idx][i]);
	 }
	 } // topological sort end

// for(int i=0; i<n; i++) cout<<sorted[i]<<" ";
// cout<<"\n";

	 MIN[sorted[0]] = cost[sorted[0]];
	 for(int i=1; i<n; i++)
	 {
	 int pre_cost=0;
	 for(int j=0; j<pre_build[sorted[i]].size(); j++)
	 {
	 pre_cost = max(pre_cost, MIN[pre_build[sorted[i]][j]]);
	 }

	 MIN[sorted[i]] = cost[sorted[i]] + pre_cost;
	 }

	 for(int i=1; i<=n; i++)
	 {
	 cout << MIN[i] << endl;
	 }
}

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

int v1, v2, v, e, sccCnt, vertexCnt;
vector<int> graph[10001];
vector<int> SCC;
vector<int> discovered;
vector<int> ans[10001];
bool printed[10001];
stack<int> st;

int Sequence(int node)
{
	int seq = discovered[node] = vertexCnt++;
	st.push(node);
	
	for(int i=0; i<graph[node].size(); i++)
	{
		int next = graph[node][i];
		
		if(discovered[next] == -1)
		{
			seq = min(seq, Sequence(next));
		}
		else if(SCC[next] == -1)
		{
			seq = min(seq, discovered[next]);
		}
	}
	
	if(seq == discovered[node])
	{
		while(true)
		{
			int t = st.top();
			st.pop();
			SCC[t] = sccCnt;
			ans[sccCnt].push_back(t);
			
			if(t == node) break;
		}
		++sccCnt;
	}
	
	return seq;
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> v >> e;
	SCC = discovered = vector<int>(10001, -1);
	
	for(int i=0; i<e; i++)
	{
		cin >> v1 >> v2;
		graph[v1].push_back(v2);
	}
	
	for(int i=1; i<=v; i++)
	{
		if(discovered[i] == -1)
		{
			Sequence(i);
		}
	}
	
	cout << sccCnt <<"\n";
	
	for(int i=0; i<=v; i++)
	{
		if(printed[SCC[i]] == false && ans[SCC[i]].size()>0)
		{
			sort(ans[SCC[i]].begin(), ans[SCC[i]].end());
			for(int j=0; j<ans[SCC[i]].size(); j++)
			{
				cout << ans[SCC[i]][j] <<" ";
			}
			cout << "-1\n";
			printed[SCC[i]] = true;
		}
	}
}

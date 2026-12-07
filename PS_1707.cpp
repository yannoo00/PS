#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

int t, v, e, from, to;
int visited[20001];
int side[20001];

vector<int> edge[200001];
bool binary = true;

void DFS(int vertex, int s)
{
	visited[vertex] = 1;
	side[vertex] = s;
	
	for(int i=0; i< edge[vertex].size(); i++)
	{
		int next = edge[vertex][i];
		
		if(visited[next])
		{
			if(side[next]==s)
			{
				binary = false;
				return;
			}
			continue;
		}
		
		DFS(next, s*(-1));
	}
}

int main(void)
{
	cin >> t;
	
	for(int i=0; i<t; i++)
	{	
		cin >> v >> e;
		binary = true;
		
		for(int j=0; j<=20001; j++) 
		{
			side[j] = 0;
			visited[j] = 0;
		}
		
		for(int j=0; j<=200001; j++) 
			edge[j].clear();
		
		for(int j=0; j<e; j++)
		{
			cin >> from >> to;
			
			edge[from].push_back(to);
			edge[to].push_back(from);
		}
		
		for(int i=1; i<=v; i++)
		{
			if(!visited[i])
			{
				DFS(i, 1);
			}
		}
		
		if(binary)
			cout<<"YES\n";
		else
			cout<<"NO\n";
		
	}
}

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>

using namespace std;

int t, n, m, v1, v2, tmp;

bool graph[501][501];
int last[501]; 
int selected[501];
bool poped[501];
vector<int> ans;

int main(void)
{
ios::sync_with_stdio(false); cin.tie(NULL);	
	
	
	cin >> t;
	
	for(int test = 0; test < t; test ++)
	{
		queue<int> q;
		ans.clear();
		vector<int> emerged;
		
		////////////////////////////////////////////////////////
		cin >> n ;
		for(int i=0; i<=n; i++)
		{
			selected[i] = 0;
			poped[i] = 0;
			for(int j=0; j<=n; j++)
			{
				graph[i][j] = 0;
			}
		}
		////////////////////////////////////////////////////////
		
		for(int i=1; i<=n; i++)
		{
			cin >> tmp;
			last[tmp] = i;
			emerged.push_back(tmp);
			
			for(int j=0; j<emerged.size()-1; j++)
			{
				graph[emerged[j]][tmp] = 1; // 순위가 더 높은 쪽에서 낮은 쪽으로 간선 만듦
				selected[tmp]++;
			}
		}
		cin >> m;
		
		for(int i=1; i<=m; i++)
		{
			cin >> v1 >> v2; //둘의 순위가 바뀜
			
			if(graph[v2][v1] == 1) 
			{
				graph[v1][v2] = 1; //순위가 더 높은 쪽에서 낮은 쪽으로 간선 만듦
				selected[v2] ++;
				graph[v2][v1] = 0;
				selected[v1] --;
			}
			else
			{
				graph[v2][v1] = 1;
				selected[v1] ++;
				graph[v1][v2] = 0;
				selected[v2] --;
			}
		}//graph 만들기 끝.
		
		for(int i=1; i<=n; i++)
		{
			if(selected[i] == 0)
			{
				q.push(i);
				//ans.push_back(i);
			}
		}
		
		int available = true;
		
		while(!q.empty())
		{
			if(q.size()>=2)
			{
				cout << "?\n";
				available = false;
				break;
			}
			
			int cur = q.front();
			ans.push_back(cur);
			
			if(poped[cur])
			{
				cout << "IMPOSSIBLE\n";
				available = false;
				break;
			}
			
			q.pop();
			poped[cur] = true;
			
			for(int i=1; i<=n; i++)
			{
				if(graph[cur][i])
				{
					selected[i]--;
					if(selected[i]==0)
					{
						q.push(i);
						//ans.push_back(i);
					}
				}
			}
		}
		
		if(available)
		{
			if(ans.size()<n)
			{
				cout << "IMPOSSIBLE\n";
			}
			else
			{
				for(int i=0; i<ans.size(); i++)
				{
					cout << ans[i] << " ";
				}
				cout <<"\n";	
			}
		}
	} 
}

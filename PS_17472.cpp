#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <vector>
#include <queue>
#include <string>
#include <cmath>

using namespace std;

int type;
int num=1;
int map[10][10];
int group[10][10];
bool visited[10][10];
vector<pair<int, int>> vertex;
vector<pair<int , pair<pair<int, int>, pair<int, int>>>> edge;
priority_queue<pair<int, pair<pair<int, int>, pair<int, int>>>> pq;

pair<int, int> moving[4] = {{0, 1}, {0, -1}, {-1, 0}, {1, 0}};

int parent[100];
int n, m, sum;

int Find(int node)
{
	if(parent[node] == node)
		return node;
	return parent[node] = Find(parent[node]);
}

void DFS(int r, int c)
{
	group[r][c] = num;
	visited[r][c] = true;
	
	 for(int i=0; i<4; i++)
	{
		int next_r = r + moving[i].first;
		int next_c = c + moving[i].second;
		
		if(next_r >= 0 && next_r<n && next_c>=0 && next_c<m)
		{
			if(map[next_r][next_c]==1 && !visited[next_r][next_c])
			{
				DFS(next_r, next_c);
			}	
			else if(map[next_r][next_c] == 0)
			{
//cout << "called";				
				if(moving[i].first == 0) // first가 0, 즉 row는 그대로, col 값이 변한 상태
				{
					int direct = moving[i].second;
					int weight = direct;
					int dist = 0;
					while(next_c+weight >= 0 && next_c+weight < m) 
					{
						dist++;
						if(map[next_r][next_c+weight]==1) // 다리를 이어서 1(땅)을 만난 경우
						{
							if(dist >= 2) //다리 길이가 2 이상이다
							{
//edge.push_back({dist ,{{r, c}, {next_r, next_c+weight}}});
								pq.push({-(dist), {{r, c}, {next_r, next_c+weight}}});
								break;
							}
							else //다리 길이가 1인데 땅을 만났다면 break
								break;
						}
						weight += direct;
					}
				}
				else //moving[i].second == 0;
				{
//cout<<"called2";					
					int direct = moving[i].first;
					int weight = direct;
					int dist = 0;
					while(next_r+weight >= 0 && next_r+weight < n) 
					{
						dist++;
						if(map[next_r+weight][next_c]) // 다리를 이어서 1(땅)을 만난 경우
						{
							if(dist >= 2) //다리 길이가 2 이상이다
							{
//edge.push_back({dist ,{{r, c}, {next_r+weight, next_c}}});
								pq.push({-(dist), {{r,c}, {next_r+weight, next_c}}});
								break;
							}
							else //다리 길이가 1인데 땅을 만났다면 break
								break;
						}
						weight += direct;
					}
				}
			}
		}
	}
}

int main(void)
{
	cin >> n >> m ;
	
	for(int i=0; i<100; i++) parent[i] = i;
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<m; j++)
		{
			cin >> type;
			map[i][j] = type;
			// if(type)
			// 	vertex.push_back({i, j});
		}
	}
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<m; j++)
		{
			if(map[i][j]==1 && !visited[i][j])
			{
				DFS(i, j);
				num++;
			}
		}
	}
	
// cout << "group:\n";
// for(int i=0; i<n; i++)
// {
// 	for(int j=0; j<m; j++)
// 	{
// 		cout << group[i][j]<<" ";
// 	}
// 	cout << "\n"; 
// }
// cout << "edge:"<<edge.size()<<"\n";
// for(int i=0; i<edge.size(); i++)
// {
// 	cout << edge[i].first<<": ("<<edge[i].second.first.first<<","<<edge[i].second.first.second<<")"
// 		<<"("<< edge[i].second.second.first << "," << edge[i].second.second.second <<")\n";
// }
	
	
	int cost;
	int g1, g2;
	int r1, r2, c1, c2, p1, p2;
	while(!pq.empty())
	{
		cost = -pq.top().first;
		r1 = pq.top().second.first.first;
		c1 = pq.top().second.first.second;
		r2 = pq.top().second.second.first;
		c2 = pq.top().second.second.second;
		pq.pop();
		
		g1 = group[r1][c1];
		g2 = group[r2][c2];
		
		p1 = Find(g1);
		p2 = Find(g2);
	
		if(p1 != p2)
		{
			parent[p2] = p1;
			sum += cost;
//cout<< "cost:"<<cost<<endl;			
		}
	}
	
	
	int integral= -1;
	int p;
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<m; j++)
		{
			if(group[i][j]!=0)
			{
				p = Find(group[i][j]);
				if(integral!=-1 && integral!=p)
				{
					cout << -1;
					return 0;
				}	
					
				integral = p;
			}
		}
	}
	cout << sum;
}

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <string>
#include <stack>

using namespace std;

int INF = 987654321;
int n, m, from, to, weight;
int mini[101][101];
int path[101][101];

vector<int> temp;

void FindPath(int start, int end) //서로 연결 되어있다는 가정 하에만 호출하는 함수
{	
	if(path[start][end] == 0)
	{
		temp.push_back(start);
		temp.push_back(end);
		return;
	}
		
	int mid = path[start][end];
	
//cout << "called ";
	FindPath(start, mid); //left
	temp.pop_back();
	FindPath(mid, end); //right
}

int main(void)
{
	cin >> n >> m;
	
	for(int i=0; i<101; i++)
		for(int j=0; j<101; j++)
			mini[i][j] = INF;
	
	for(int i=0; i<m; i++)
	{
		cin >> from >> to >> weight;
		mini[from][to] = min(weight, mini[from][to]);
	}
	
	for(int i=1; i<=n; i++)
	{
		for(int j=1; j<=n; j++)
		{
			for(int k=1; k<=n; k++)
			{
				if( j==k || i==j || i==k) continue;
				if(mini[j][k] > mini[j][i] + mini[i][k])
				{
					mini[j][k] = mini[j][i]+mini[i][k];
					path[j][k] = i;
				}
			}
		}
	}
	
	for(int i=1; i<=n; i++)
	{
		for(int j=1; j<=n; j++)
		{
			if(mini[i][j] == INF)
				mini[i][j] = 0;
			
			cout << mini[i][j] << " ";
		}
		cout << "\n";
	}
	
///////////////////////////////////////////////////////////
	
	for(int i=1; i<=n; i++)
	{
		for(int j=1; j<=n; j++)
		{
			if(mini[i][j] == 0)
			{
				cout << 0 << "\n";
				continue;
			}	
			temp.clear();	
			
			FindPath(i,j);
			
			cout << temp.size() <<" ";
			for(int k = 0;  k < temp.size(); k++)
				cout << temp[k] << " ";
			cout << "\n";
		}
	}
}

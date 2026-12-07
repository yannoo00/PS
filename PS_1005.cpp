#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int relation[1001][1001]; // row를 짓기 위해 column이 선행되어야 하면 1
int built[1001]; //이미 지어졌으면 1
int building_cost[1001]; // 건물 순서대로 cost 저장
int lowest_cost[1001]; // 해당 건물을 짓는데에 필요한 가장 낮은 cost 저장
int T;
int n, k;

int DFS(int num, int cost)
{
	//int MIN = 9999999;
	int MAX = 0;
	int tmp = 0;
	
	for(int i=1; i<=n; i++)
	{
		if(relation[num][i]==1) //i가 선행되어야 한다
		{
//cout<<"HERE!";
			if(built[i] == 0) //i가 안지어졌다면
				tmp = DFS(i, building_cost[i]);
			else
				tmp = lowest_cost[i];
			
			if( MAX < tmp )
				MAX = tmp;
		}
	}

	built[num] = 1;
	
	//if(MIN > 100000)
	//	MIN = 0;
	
	lowest_cost[num] = MAX + cost;
	return lowest_cost[num];
}

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	
	cin >> T;
	for(int testCase = 0; testCase < T; testCase ++)
	{
		cin >> n >> k;
		///////////////////
		for(int i=0; i<1001; i++)
		{
			built[i] = 0;
			building_cost[i] = 0;
			for(int j=0; j<1001; j++)
			{
				relation[i][j] = 0;
			}
		}
		//////////////////
		
		
		for(int i=1; i<=n; i++)
		{
			cin >> building_cost[i];
		}
		
		int before, after;
		for(int i=0; i<k; i++)
		{
			cin >> before >> after;
			relation[after][before] = 1;
		}
	
	
		int for_win;
		cin >> for_win; 

		cout << DFS(for_win, building_cost[for_win]) <<"\n";

	}
}

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <stack>

using namespace std;

int n, h; // n은 항상 짝수

int wall[500000]; //i번째 구간을 비행할 때 부딪히게 되는 벽의 수.
int wall2[500000]; //i번째 구간을 비행할 때 부딪히게 되는 벽의 수.
//vector<int> bottomUp;
//vector<int> topDown;
int topDown[500001];
int bottomUp[500001];
int main()
{
	cin.tie(NULL);
	ios::sync_with_stdio(false);

	cin >> n >> h;

	//석 종 석 종 == 아래에서부터, 위에서부터, ... 
	//일단 아래서부터 생각해보자. 
	int tmp;
	for(int i=1; i<=n; i++)
	{
		cin >> tmp;

		if(i%2==1)
		{
			//bottomUp.push_back(tmp[i]);
			bottomUp[tmp] ++;
		}
		else
		{
			//topDown.push_back(tmp[i]);
			topDown[tmp]++;
		}
	}

	wall[h] = bottomUp[h]; //아래서부터 자라서 높이 h에 닿는건 h높이 가진 석순 뿐
	for(int i=h-1; i>=1; i--) //내려오면서 bottomUp 검사
	{
		wall[i] += wall[i+1] + bottomUp[i]; //더 위에 레벨이 닿는건 당연히 더 아래인 애도 다 닿음. +자신 레벨에서 새로 닿게 되는 양
	}
	for(int i=1; i<=h; i++)
	{
		wall2[i] += wall2[i-1] + topDown[h-i+1]; //더 아래 애가 닿는 topDown은 당연히 닿고 + 자신 레벨에서 새로 닿게 되는 양
	}

	int MIN = 987654321;
	int cnt = 0;
	for(int i=1; i<= h; i++) // 구간에 따라 총 닿게 되는 벽의 수
	{
		wall[i] += wall2[i];
		if(MIN > wall[i])
		{
			MIN = wall[i];
			cnt = 1;
		}
		else if(MIN == wall[i])
		{
			cnt ++;
		}
	}
	cout << MIN <<" "<<cnt;
}

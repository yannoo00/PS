#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int n, T;

int dp[1001][1001];
vector<int> cards;

/* l부터 r까지의 카드가 남았을 때 근우가 취할 수 있는 최대값
*/
int Recursion(int l, int r, int turn)
{
	if(dp[l][r]!=0)
		return dp[l][r];
	if(l > r)
		return 0;

	if(turn%2 == 1) //근우 차례
	{
		return dp[l][r] = max( Recursion(l+1, r, turn+1) + cards[l], Recursion(l, r-1, turn+1) + cards[r] );
	}
	else //명우 차례. 
	{
		return dp[l][r] = min( Recursion(l+1, r, turn+1), Recursion(l, r-1, turn+1));
	}

}

int main()
{
	cin.tie(NULL);
	ios::sync_with_stdio(false);

	cin >> T;
	for(int t = 0; t < T; t++)
	{
		cin >> n;
		
		//초기화
		cards.clear();
		cards.push_back(0);   // idx 1 부터 시작 

		for(int i=0; i<=n; i++)
		{
			for(int j=0; j<=n; j++)
				dp[i][j] = 0;
		}
		//초기화

		int tmp{0};
/* 매 선택마다 좌/우 중 최대값 선택 아님. 다른 경우가 최대일 수 있음 (not 그리디)
두 플레이어 모두 최상의 결과 얻으려 함. ->  답이 하나로 정해져있음 

현재 상태에서의 최선 -> 이전 상태에서의 최선 + 카드 값 
한 플레이어 기준 다음 자기 차례에는 이전 차례보다 카드 수 -= 2

dp[i][j] = l=i, r=j일 때의 최대 합 

(i==j)인 경우 중에서 가장 큰 값 == 1P가 얻으려고 하는 값
*/
		for(int i=0; i<n; i++)
		{
			cin >> tmp;
			cards.push_back(tmp);
		}
		cout << Recursion(1, n, 1) <<"\n";
	}
}

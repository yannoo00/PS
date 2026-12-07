#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

int M = 1000000007;
int n;
int arr[10001];
int dp[2][10001];

int main()
{
	cin.tie(NULL);
	ios::sync_with_stdio(false);

	cin >> n;

	for(int i=0; i<n; i++)
	{
		cin >> arr[i];
	}
	
	if(arr[0]!= -1 && arr[0]!= 0) //처음 열이 -1이거나 0이 아니라면 가능한 경우가 없다
	{
		cout << 0;
		return 0;
	}

	dp[0][0] = 1; 
	arr[n-1] = 0;
	for(int j=1; j<n; j++) //2번째 열부터 모든 열에 대해서 check (첫째 열은 어차피 0)
	{
		if(arr[j] != -1) // 도둑맞은 열이 아니라면
		{
			//모든 높이에 대한 경우를 구하는게 아니라 정해진 높이에 대한 경우만 구한다
			int height = arr[j];
			if(height == 0)
			{
				dp[1][height] = (dp[0][height] + dp[0][height+1])%M;
			}
			else
			{
				dp[1][height] = ((dp[0][height] + dp[0][height+1])%M + dp[0][height-1])%M;
			}

			for(int i=0; i<=n/2; i++)
			{
				if(i != height)
					dp[1][i] = 0;
			}
		}

		else //도둑맞은 열이면 모든 경우가 가능함
		{
			dp[1][0] = (dp[0][0]%M + dp[0][1]%M) %M;

			for(int i=1; i<=n/2; i++)
			{
				dp[1][i] = ((dp[0][i]%M + dp[0][i-1]%M)%M + dp[0][i+1]%M)%M;
			}
		}

		// 현재 결과 -> 이전 결과
		for(int i=0; i<=n/2; i++)
		{
			dp[0][i] = dp[1][i];
			dp[1][i] = 0;
//cout <<"height:"<<i <<" " <<dp[0][i] << " ";			
		}
//cout<<endl;		
	}
	//지금 저장되어있는 dp는 마지막 열의 높이에 대한 경우의 수
	cout << dp[0][0];
}

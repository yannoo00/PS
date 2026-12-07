#include <iostream>
#include <algorithm>
#include <stack>

using namespace std;

int dp[1000][2];

int main(void)
{
	int n;
	cin >> n;
	
	int arr[1000] = {};
	for(int i=0; i<n; i++)
		cin >> arr[i];
	
	dp[0][0]=1;
	int MAX = 0;
	int mIdx = 0;
	
	
	for(int i=0; i<n; i++)
	{
		dp[i][1] = i;
	}
	
	for(int i = 1; i<n; i++)
	{
		for(int j = i-1; j>=0; j--)
		{
			if(arr[j]<arr[i] && dp[j][0]>dp[i][0])
			{
				dp[i][0] = dp[j][0];
				dp[i][1] = j;
			}
		}

		dp[i][0]++;
		
		if(dp[i][0]>MAX)
		{
			MAX = dp[i][0];
			mIdx = i;
		}
	}
	if(n==1)
		cout << 1 << endl;
	else
		cout << MAX <<endl;
	
	
	stack<int> s;

	while(true)
	{
		s.push(arr[mIdx]);
		
		if(mIdx == dp[mIdx][1])
			break;		
		
		mIdx = dp[mIdx][1];
	}
	while(!s.empty())
	{
		cout << s.top() <<" ";
		s.pop();
	}
	
}

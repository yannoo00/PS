#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int n, m, t, sum;
int dp[55001][31];
int arr[31];

int Equal(int target, int idx, int cmp)
{
	int dif = abs(target - cmp);
	
	if(dif == 0)
		return dp[dif][idx] = 1;	
	if(idx == n)
		return dp[dif][idx] = 0;
	if(dp[dif][idx]!=-1)
		return dp[dif][idx];
	
	int pos
		= Equal(target, idx+1, cmp+arr[idx])
		+ Equal(target, idx+1, cmp)
		+ Equal(target+arr[idx], idx+1, cmp);
	if(pos >= 1) pos = 1;
	
	return dp[dif][idx] = pos;
}

int main(void)
{
	cin >> n;
	for(int i=0; i<=55000; i++) 
	{
		for(int j=0; j<=30; j++)
			dp[i][j] = -1;
	}
	for(int i=0; i<n; i++)
	{
		cin >> arr[i];
		sum += arr[i];
	}
		
	cin >> m;
	for(int i=0; i<m; i++)
	{
		cin >> t;
		
		if(Equal(t, 0, 0))
			cout << "Y ";
		else
			cout << "N ";
	}
}

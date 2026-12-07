#include <iostream>
#include <algorithm>
#include <cstdlib>

using namespace std;

int cnt; // length of sequence

int dp[5][5][100002];
int arr[100002];

int Calculator(int x, int y)
{
	if(x == 0)
		return 2;
	
	if(abs(x-y)==2)
		return 4;
	
	if(abs(x-y)==0)
		return 1;
	
	else
		return 3;
}

int DFS(int left, int right,int idx )
{	
	if(left == right)
		return 999999;
	if(idx == cnt-1) //다음index가 없고 자신이 마지막 index라면 cost를 return
		return 0;	
	if(dp[left][right][idx]!=0) //이미 등장한 적 있는 dp라면.
		return dp[left][right][idx];

	dp[left][right][idx] 
	= min(DFS( left, arr[idx+1], idx+1) + Calculator(right, arr[idx+1]),
	DFS(arr[idx+1], right, idx+1) + Calculator(left, arr[idx+1]));
	
	return dp[left][right][idx];
}

int main(void)
{
	int k=0;
	
	cin >> k;
	if(!k)
	{
		cout << 0;
		return 0;
	}
	else
		arr[cnt] = k;
	cnt++;
	
	while(true)
	{
		cin >> k;
		if(!k)
			break;
		
		arr[cnt] = k;
		cnt++;
	}
	
	cout << DFS(arr[0], 0, 0) +2;	
}

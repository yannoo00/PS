#include <iostream>
#include <algorithm>

using namespace std;

int main(void)
{
	 int dp[10001] = {};
	 int coin[101]={};
	 
	 int n , k;
	 cin >> n >> k;
	 
	 for(int i= 1; i <=n; i++)
	 {
	 cin >> coin[i];
	 }
	 sort(coin, coin+n+1);
	 
	 for(int i = 0; i<= k; i++)
	 dp[i] = 10001;
	 
	 for(int i = 1; i<= n; i++)
	 {
	 for(int j = coin[i]; j <= k; j++)
	 {
	 if(j%coin[i]==0)
	 dp[j] = j/coin[i];
	 else if(dp[j-coin[i]]!=-1)
	 dp[j] = min(dp[j-coin[i]]+1, dp[j]);
	 }
	 }
	 
	 //for(int i=0;i<=k;i++)
	 //    cout<<dp[i]<<" ";
	 
	 if(dp[k]==10001)
	 cout<<-1;
	 else
	 cout << dp[k];
}

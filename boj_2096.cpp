#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int n, k;
int arr[100000][3];
int prev_dp[3];
int dp[3];

int main()
{  
	 cin >> n;

	 for(int i=0; i<n; i++)
	 {
	 for(int j=0; j<3; j++)
	 {
	 cin >> k;
	 arr[i][j] = k;
	 }
	 }

	 if(n == 1)
	 {
	 cout << max(max(arr[0][0], arr[0][1]), arr[0][2]) << " "
	 << min(min(arr[0][1], arr[0][0]), arr[0][2]);
	 return 0;
	 }

	 prev_dp[0] = arr[0][0];
	 prev_dp[1] = arr[0][1];
	 prev_dp[2] = arr[0][2];

	 for(int i=1; i<n; i++)
	 {
	 dp[0] = arr[i][0] + max(prev_dp[0], prev_dp[1]);
	 dp[1] = arr[i][1] + max(max(prev_dp[0], prev_dp[1]), prev_dp[2]);
	 dp[2] = arr[i][2] + max(prev_dp[1], prev_dp[2]);

	 prev_dp[0] = dp[0];
	 prev_dp[1] = dp[1];
	 prev_dp[2] = dp[2];
	 }

	 cout << max(dp[2], max(dp[0], dp[1])) << " ";

	 prev_dp[0] = arr[0][0];
	 prev_dp[1] = arr[0][1];
	 prev_dp[2] = arr[0][2];

	 for(int i=1; i<n; i++)
	 {
	 dp[0] = arr[i][0] + min(prev_dp[0], prev_dp[1]);
	 dp[1] = arr[i][1] + min(min(prev_dp[0], prev_dp[1]), prev_dp[2]);
	 dp[2] = arr[i][2] + min(prev_dp[1], prev_dp[2]);
	 
	 prev_dp[0] = dp[0];
	 prev_dp[1] = dp[1];
	 prev_dp[2] = dp[2];
	 }

	 cout << min(min(dp[0], dp[1]), dp[2]);
}

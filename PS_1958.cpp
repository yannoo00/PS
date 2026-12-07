
#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>

using namespace std;

string s1, s2, s3;
int dp[101][101][101];

int main()
{
	 for (int i = 0; i < 101; i++)
	 for (int j = 0; j < 101; j++)
	 for (int k = 0; k < 101; k++)
	 dp[i][j][k] = 0;

	 cin >> s1 >> s2 >> s3;

	 for (int i = 0; i < s1.length(); i++)
	 {
	 for (int j = 0; j < s2.length(); j++)
	 {
	 for (int k = 0; k < s3.length(); k++)
	 {
	 if(s3[k]==s1[i] && s3[k]==s2[j])
	 {
	 
	 dp[i+1][j+1][k+1] = dp[i+1-1][j+1-1][k+1-1] + 1;
	 //cout << i << "," << j << "," << k << " occured!!\n";
	 }
	 else //다 다를 때
	 {
	 dp[i+1][j+1][k+1] = max(dp[i+1][j+1][k+1 - 1], max(dp[i+1 - 1][j+1][k+1], dp[i+1][j+1 - 1][k+1]));
	 }
	 }
	 }
	 }

	 cout << dp[s1.length()][s2.length()][s3.length()];

}

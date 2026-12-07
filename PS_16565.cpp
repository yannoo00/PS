#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>

using namespace std;

int n, ans;
int MOD = 10007;

int comb[53][53];

int main()
{   
	 cin >> n;

	 for(int i=0; i<=52; i++)
	 {
	 for(int j=0; j<=i; j++)
	 {
	 if(j==0 || i==j) comb[i][j] = 1;
	 else
	 {
	 comb[i][j] = (comb[i-1][j] + comb[i-1][j-1]) %MOD;
	 }
	 }
	 }

	 // int starter = 13-(52-n);
	 // if(starter <=0) starter = 1;

	 for(int i=1; i<=n/4; i++)
	 {
	 if(i%2 == 1)
	 ans = (ans + (comb[13][i] * comb[52-(4*i)][n-(4*i)]) %MOD) %MOD;
	 else
	 ans = (ans+MOD - (comb[13][i] * comb[52-(4*i)][n-(4*i)]) %MOD) %MOD;
	 }

	 cout << ans;
}

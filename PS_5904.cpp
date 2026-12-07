//5094 moo
#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int n;
//m =1 , 0 = 1 이라고 하자.
// S(k) = S(k-1) + (m + for(int i=0; i<k+2; i++) o) + S(k-1)
// n(<=1000,000,000)번째 

long long int len[50];

int DivideConquer(int k)
{
	 if(k == 0)
	 {
	 if(n==1)
	 return 1;
	 else
	 return 0;
	 }

	 if(n > len[k-1] && n <= len[k-1] + k+3 )
	 {
	 if(n == len[k-1]+1)
	 return 1;
	 else
	 return 0;
	 }
	 else
	 {
	 if(n > len[k-1] + k+3 )
	 n -= len[k-1] + k+3;

	 return DivideConquer(k-1);
	 }
}

int main()
{   
	 cin >> n;

	 len[0] = 3;
	 int idx = 1;

	 while(true)
	 {
	 len[idx] = len[idx-1]*2 + (idx+3);
//cout<<"len["<<idx<<"]: "<<len[idx]<<endl;

	 if(len[idx]>=n)
	 break;
	 idx++;
	 }
//cout<<idx<<endl;
	 //len[idx] = 현재 문자열의 길이
	 
	 char ans='m';
	 if(!DivideConquer(idx))
	 ans='o';

	 cout << ans;
}
